#include "ARMBackend.h"

#include "../../IR.h"

#include <cstdint>
#include <cstring>
#include <stdexcept>

/**
 * Backend ARM64 (AArch64)
 * -----------------------
 * Ce fichier convertit les instructions IR (Operation::...) en assembleur ARM64.
 *
 * Convention générale utilisée ici :
 * - Registres entiers 32 bits : w0..wN
 * - Registres pointeurs/entiers 64 bits : x0..xN
 * - Registres flottants : d0..dN
 * - Base de frame locale : x29 (frame pointer)
 *
 * Représentation des adresses locales :
 * - Les variables stack sont encodées sous forme de chaîne "[x29, #-offset]".
 * - Les symboles globaux sont résolus via adrp/add puis ldr/str.
 */

namespace
{
    // Helpers de bas niveau pour l'émission assembleur.

    bool isImmediateParam(const std::string &p)
    {
        // Dans l'IR, les constantes sont encodées avec '#', ex: "#42".
        return !p.empty() && p[0] == '#';
    }

    std::string mangleSymbol(const std::string &s)
    {
#ifdef __APPLE__
        // Sur macOS, les symboles C sont préfixés par '_' en assembleur Mach-O.
        if (!s.empty() && s[0] == '_')
            return s;
        return "_" + s;
#else
        return s;
#endif
    }

    bool isLocalAddr(const std::string &addr)
    {
        // Convention interne: une adresse locale commence par '['.
        return !addr.empty() && addr[0] == '[';
    }

    int parseLocalOffset(const std::string &addr)
    {
        // Extrait l'immédiat de "[x29, #-123]" -> -123.
        auto posHash = addr.find('#');
        auto posEnd = addr.find(']', posHash == std::string::npos ? 0 : posHash);
        if (posHash == std::string::npos || posEnd == std::string::npos || posHash + 1 >= posEnd)
        {
            throw std::runtime_error("ARMBackend: cannot parse local address: " + addr);
        }
        return std::stoi(addr.substr(posHash + 1, posEnd - (posHash + 1)));
    }

    void emitLoadImm32(const std::string &wReg, int64_t v, std::ostream &o)
    {
        // Charge un immédiat 32 bits via movz/movk (en 16+16 bits).
        uint32_t value = static_cast<uint32_t>(v);
        uint16_t p0 = static_cast<uint16_t>(value & 0xFFFFu);
        uint16_t p1 = static_cast<uint16_t>((value >> 16) & 0xFFFFu);

        o << "    movz " << wReg << ", #" << p0 << "\n";
        if (p1 != 0)
        {
            o << "    movk " << wReg << ", #" << p1 << ", lsl #16\n";
        }
    }

    void emitLoadImm64(const std::string &xReg, uint64_t value, std::ostream &o)
    {
        // Charge un immédiat 64 bits via 4 morceaux de 16 bits.
        uint16_t p0 = static_cast<uint16_t>(value & 0xFFFFu);
        uint16_t p1 = static_cast<uint16_t>((value >> 16) & 0xFFFFu);
        uint16_t p2 = static_cast<uint16_t>((value >> 32) & 0xFFFFu);
        uint16_t p3 = static_cast<uint16_t>((value >> 48) & 0xFFFFu);

        o << "    movz " << xReg << ", #" << p0 << "\n";
        if (p1 != 0)
            o << "    movk " << xReg << ", #" << p1 << ", lsl #16\n";
        if (p2 != 0)
            o << "    movk " << xReg << ", #" << p2 << ", lsl #32\n";
        if (p3 != 0)
            o << "    movk " << xReg << ", #" << p3 << ", lsl #48\n";
    }

    void emitLoadSymbolAddr(const std::string &sym, const std::string &dstX, std::ostream &o)
    {
        // Récupère l'adresse d'un symbole global dans dstX.
#ifdef __APPLE__
        // syntaxe @PAGE / @PAGEOFF.
        o << "    adrp " << dstX << ", " << sym << "@PAGE\n";
        o << "    add " << dstX << ", " << dstX << ", " << sym << "@PAGEOFF\n";
#else
        o << "    adrp " << dstX << ", " << sym << "\n";
        o << "    add " << dstX << ", " << dstX << ", :lo12:" << sym << "\n";
#endif
    }

    void emitLoadFromAddr(const std::string &addr, Type t, const std::string &dst, std::ostream &o)
    {
        // Charge depuis une adresse mémoire vers dst, en respectant le type.
        if (isLocalAddr(addr))
        {
            if (t == Type::CHAR)
            {
                // CHAR signé: extension de signe vers 32 bits.
                o << "    ldrsb " << dst << ", " << addr << "\n";
            }
            else
            {
                o << "    ldr " << dst << ", " << addr << "\n";
            }
            return;
        }

        emitLoadSymbolAddr(addr, "x9", o);
        if (t == Type::CHAR)
        {
            o << "    ldrsb " << dst << ", [x9]\n";
        }
        else
        {
            o << "    ldr " << dst << ", [x9]\n";
        }
    }

    void emitStoreToAddr(const std::string &src, const std::string &addr, Type t, std::ostream &o)
    {
        // Écrit src en mémoire à l'adresse addr, en respectant la taille du type.
        if (isLocalAddr(addr))
        {
            if (t == Type::CHAR)
            {
                o << "    strb " << src << ", " << addr << "\n";
            }
            else
            {
                o << "    str " << src << ", " << addr << "\n";
            }
            return;
        }

        emitLoadSymbolAddr(addr, "x9", o);
        if (t == Type::CHAR)
        {
            o << "    strb " << src << ", [x9]\n";
        }
        else
        {
            o << "    str " << src << ", [x9]\n";
        }
    }

    std::string cmpCond(Operation op)
    {
        // Mapping IR -> condition ARM pour cset.
        switch (op)
        {
        case Operation::cmp_eq:
            return "eq";
        case Operation::cmp_ne:
            return "ne";
        case Operation::cmp_lt:
            return "lt";
        case Operation::cmp_le:
            return "le";
        case Operation::cmp_gt:
            return "gt";
        case Operation::cmp_ge:
            return "ge";
        default:
            return "eq";
        }
    }

    void emitLoadOperand(const std::string &param, Type t, CFG *cfg,
                         const std::string &intReg,
                         const std::string &ptrReg,
                         const std::string &dblReg,
                         std::ostream &o)
    {
        // Charge un opérande IR dans le bon banc de registre selon son type.
        if (isImmediateParam(param))
        {
            if (isPointer(t))
            {
                // Immédiat interprété comme valeur 64 bits (adresse/pointeur).
                int64_t imm = std::stoll(param.substr(1));
                emitLoadImm64(ptrReg, static_cast<uint64_t>(imm), o);
            }
            else if (t == Type::DOUBLE)
            {
                // Un double immédiat est reconstitué via son bit-pattern.
                double d = std::stod(param.substr(1));
                uint64_t bits;
                std::memcpy(&bits, &d, sizeof(bits));
                emitLoadImm64("x9", bits, o);
                o << "    fmov " << dblReg << ", x9\n";
            }
            else
            {
                int64_t imm = std::stoll(param.substr(1));
                emitLoadImm32(intReg, imm, o);
            }
            return;
        }

        const std::string addr = cfg->IR_reg_to_asm(param);
        if (t == Type::DOUBLE)
        {
            emitLoadFromAddr(addr, Type::DOUBLE, dblReg, o);
        }
        else if (isPointer(t))
        {
            emitLoadFromAddr(addr, t, ptrReg, o);
        }
        else
        {
            emitLoadFromAddr(addr, t, intReg, o);
        }
    }

} // namespace

std::string ARMBackend::var_to_addr(int index, int size) const
{
    (void)size;
    // Convention de frame: variables locales adressées relativement à x29.
    return "[x29, #-" + std::to_string(index) + "]";
}

std::string ARMBackend::loc(const std::string &param, CFG *cfg) const
{
    // Renvoie soit l'immédiat brut, soit l'adresse ASM associée au registre IR.
    if (isImmediateParam(param))
        return param;
    return cfg->IR_reg_to_asm(param);
}

void ARMBackend::emit_instr(Operation op, Type t,
                            const std::vector<std::string> &params,
                            CFG *cfg, std::ostream &o)
{
    // Signature générale des paramètres IR selon les opérations les plus courantes :
    // - binaire arithmétique/comparaison: {dest, lhs, rhs}
    // - copy: {dest, src}
    // - ret: {value}
    // - call: {callee, dest, arg1, arg2, ...}
    // - param: {destLocal, #indexParam}
    //
    // Le backend suppose que `check`/`IRGen` ont déjà validé la cohérence de type.
    // Ici, on fait surtout le mapping type -> registres/instructions machine.

    // L(i) = localisation ASM du i-ème paramètre IR (adresse mémoire ou immédiat).
    auto L = [&](int i)
    { return loc(params[i], cfg); };

    switch (op)
    {
    case Operation::ldconst:
        // Charge une constante IR dans la destination.
        if (t == Type::DOUBLE)
        {
            double dval = std::stod(params[1].substr(1));
            uint64_t bits;
            std::memcpy(&bits, &dval, sizeof(bits));
            emitLoadImm64("x0", bits, o);
            o << "    fmov d0, x0\n";
            emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        }
        else if (isPointer(t))
        {
            emitLoadImm64("x0", static_cast<uint64_t>(std::stoll(params[1].substr(1))), o);
            emitStoreToAddr("x0", L(0), t, o);
        }
        else
        {
            emitLoadImm32("w0", std::stoll(params[1].substr(1)), o);
            emitStoreToAddr("w0", L(0), t, o);
        }
        break;

    case Operation::copy:
    {
        // Copie typée source -> destination (gestion spéciale des pointeurs et casts implicites).
        Type destType = cfg->get_var_type(params[0]);
        bool srcIsImmediate = isImmediateParam(params[1]);
        Type srcType = srcIsImmediate ? Type::INT : cfg->get_var_type(params[1]);

        if (destType == Type::DOUBLE)
        {
            emitLoadOperand(params[1], Type::DOUBLE, cfg, "w0", "x0", "d0", o);
            emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        }
        else if (isPointer(destType))
        {
            if (srcType == Type::INT)
            {
                emitLoadOperand(params[1], Type::INT, cfg, "w0", "x0", "d0", o);
                o << "    sxtw x0, w0\n";
            }
            else
            {
                emitLoadOperand(params[1], destType, cfg, "w0", "x0", "d0", o);
            }
            emitStoreToAddr("x0", L(0), destType, o);
        }
        else
        {
            emitLoadOperand(params[1], srcType, cfg, "w0", "x0", "d0", o);
            emitStoreToAddr("w0", L(0), destType, o);
        }
        break;
    }

    case Operation::neg:
        // Négation unaire: fneg pour double, neg pour entier.
        if (t == Type::DOUBLE)
        {
            emitLoadOperand(params[1], Type::DOUBLE, cfg, "w0", "x0", "d0", o);
            o << "    fneg d0, d0\n";
            emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        }
        else
        {
            emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
            o << "    neg w0, w0\n";
            emitStoreToAddr("w0", L(0), t, o);
        }
        break;

    case Operation::not_:
        // NOT logique: résultat toujours entier 0/1.
        emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
        o << "    cmp w0, #0\n";
        o << "    cset w0, eq\n";
        emitStoreToAddr("w0", L(0), Type::INT, o);
        break;

    case Operation::add:
        // Addition arithmétique (entier ou flottant).
        if (t == Type::DOUBLE)
        {
            emitLoadOperand(params[1], Type::DOUBLE, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], Type::DOUBLE, cfg, "w1", "x1", "d1", o);
            o << "    fadd d0, d0, d1\n";
            emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        }
        else
        {
            emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], t, cfg, "w1", "x1", "d1", o);
            o << "    add w0, w0, w1\n";
            emitStoreToAddr("w0", L(0), t, o);
        }
        break;

    case Operation::sub:
        // Soustraction arithmétique.
        if (t == Type::DOUBLE)
        {
            emitLoadOperand(params[1], Type::DOUBLE, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], Type::DOUBLE, cfg, "w1", "x1", "d1", o);
            o << "    fsub d0, d0, d1\n";
            emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        }
        else
        {
            emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], t, cfg, "w1", "x1", "d1", o);
            o << "    sub w0, w0, w1\n";
            emitStoreToAddr("w0", L(0), t, o);
        }
        break;

    case Operation::mul:
        // Multiplication arithmétique.
        if (t == Type::DOUBLE)
        {
            emitLoadOperand(params[1], Type::DOUBLE, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], Type::DOUBLE, cfg, "w1", "x1", "d1", o);
            o << "    fmul d0, d0, d1\n";
            emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        }
        else
        {
            emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], t, cfg, "w1", "x1", "d1", o);
            o << "    mul w0, w0, w1\n";
            emitStoreToAddr("w0", L(0), t, o);
        }
        break;

    case Operation::div:
        // Division signée entière (sdiv) ou flottante (fdiv).
        if (t == Type::DOUBLE)
        {
            emitLoadOperand(params[1], Type::DOUBLE, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], Type::DOUBLE, cfg, "w1", "x1", "d1", o);
            o << "    fdiv d0, d0, d1\n";
            emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        }
        else
        {
            emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], t, cfg, "w1", "x1", "d1", o);
            o << "    sdiv w0, w0, w1\n";
            emitStoreToAddr("w0", L(0), t, o);
        }
        break;

    case Operation::mod:
        // Modulo entier: r = a - (a / b) * b.
        emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
        emitLoadOperand(params[2], t, cfg, "w1", "x1", "d1", o);
        o << "    sdiv w2, w0, w1\n";
        o << "    msub w0, w2, w1, w0\n";
        emitStoreToAddr("w0", L(0), t, o);
        break;

    case Operation::band:
        // ET bit-à-bit.
        emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
        emitLoadOperand(params[2], t, cfg, "w1", "x1", "d1", o);
        o << "    and w0, w0, w1\n";
        emitStoreToAddr("w0", L(0), t, o);
        break;

    case Operation::bor:
        // OU bit-à-bit.
        emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
        emitLoadOperand(params[2], t, cfg, "w1", "x1", "d1", o);
        o << "    orr w0, w0, w1\n";
        emitStoreToAddr("w0", L(0), t, o);
        break;

    case Operation::bxor:
        // XOR bit-à-bit.
        emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
        emitLoadOperand(params[2], t, cfg, "w1", "x1", "d1", o);
        o << "    eor w0, w0, w1\n";
        emitStoreToAddr("w0", L(0), t, o);
        break;

    case Operation::cmp_eq:
    case Operation::cmp_ne:
    case Operation::cmp_lt:
    case Operation::cmp_le:
    case Operation::cmp_gt:
    case Operation::cmp_ge:
    {
        // Comparaisons: produit un booléen normalisé 0/1 via cset.
        std::string cond = cmpCond(op);

        if (t == Type::DOUBLE)
        {
            emitLoadOperand(params[1], Type::DOUBLE, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], Type::DOUBLE, cfg, "w1", "x1", "d1", o);
            o << "    fcmp d0, d1\n";
        }
        else
        {
            emitLoadOperand(params[1], t, cfg, "w0", "x0", "d0", o);
            emitLoadOperand(params[2], t, cfg, "w1", "x1", "d1", o);
            o << "    cmp w0, w1\n";
        }
        o << "    cset w0, " << cond << "\n";
        emitStoreToAddr("w0", L(0), Type::INT, o);
        break;
    }

    case Operation::land:
    {
        // ET logique (niveau backend):
        // - évalue params[1], saute vers false si 0
        // - évalue params[2], saute vers false si 0
        // - sinon résultat = 1
        // NB: le vrai court-circuit global dépend aussi de la génération IR en amont.
        static int counter = 0;
        int id = counter++;
        std::string lblFalse = ".Larm_land_false_" + std::to_string(id);
        std::string lblEnd = ".Larm_land_end_" + std::to_string(id);

        // w0 = lhs
        emitLoadOperand(params[1], Type::INT, cfg, "w0", "x0", "d0", o);
        // Si lhs == 0 alors résultat false immédiat.
        o << "    cbz w0, " << lblFalse << "\n";

        // w0 = rhs (réutilisation de registre)
        emitLoadOperand(params[2], Type::INT, cfg, "w0", "x0", "d0", o);
        // Si rhs == 0 alors résultat false.
        o << "    cbz w0, " << lblFalse << "\n";

        // lhs != 0 et rhs != 0 => true
        o << "    mov w0, #1\n";
        o << "    b " << lblEnd << "\n";
        o << lblFalse << ":\n";
        // Chemin false
        o << "    mov w0, #0\n";
        o << lblEnd << ":\n";
        // Écriture du booléen normalisé (0/1) en mémoire IR.
        emitStoreToAddr("w0", L(0), Type::INT, o);
        break;
    }

    case Operation::lor:
    {
        // OU logique (niveau backend):
        // - si params[1] != 0 => true
        // - sinon teste params[2]
        // - résultat final normalisé à 0/1
        static int counter = 0;
        int id = counter++;
        std::string lblTrue = ".Larm_lor_true_" + std::to_string(id);
        std::string lblFalse = ".Larm_lor_false_" + std::to_string(id);
        std::string lblEnd = ".Larm_lor_end_" + std::to_string(id);

        // w0 = lhs
        emitLoadOperand(params[1], Type::INT, cfg, "w0", "x0", "d0", o);
        // Si lhs != 0 alors true immédiat.
        o << "    cbnz w0, " << lblTrue << "\n";

        // Sinon, on lit rhs dans w0.
        emitLoadOperand(params[2], Type::INT, cfg, "w0", "x0", "d0", o);
        // rhs == 0 => false
        o << "    cbz w0, " << lblFalse << "\n";

        // Chemin true
        o << lblTrue << ":\n";
        o << "    mov w0, #1\n";
        o << "    b " << lblEnd << "\n";
        o << lblFalse << ":\n";
        // Chemin false
        o << "    mov w0, #0\n";
        o << lblEnd << ":\n";
        // Store du booléen final.
        emitStoreToAddr("w0", L(0), Type::INT, o);
        break;
    }

    case Operation::ret:
        // Place la valeur de retour dans le registre ABI attendu (w0/x0/d0).
        if (t == Type::DOUBLE)
        {
            emitLoadOperand(params[0], Type::DOUBLE, cfg, "w0", "x0", "d0", o);
        }
        else if (isPointer(t))
        {
            emitLoadOperand(params[0], t, cfg, "w0", "x0", "d0", o);
        }
        else
        {
            emitLoadOperand(params[0], t, cfg, "w0", "x0", "d0", o);
        }
        break;

    case Operation::call:
    {
        // Appel de fonction:
        // - arguments entiers/pointeurs: x0..x7 (ici sous-ensemble utilisé)
        // - arguments flottants: d0..d7
        // - valeur de retour dans x0/w0/d0
        const std::string &callee = params[0];
        const std::string &dest = params[1];

        // ni: index du prochain registre entier/pointeur (x0, x1, ...)
        // nf: index du prochain registre flottant (d0, d1, ...)
        int ni = 0, nf = 0;
        for (int i = 2; i < static_cast<int>(params.size()); ++i)
        {
            Type argType = isImmediateParam(params[i]) ? Type::INT : cfg->get_var_type(params[i]);
            if (argType == Type::DOUBLE)
            {
                // Argument floating-point -> d{nf}
                emitLoadOperand(params[i], Type::DOUBLE, cfg, "w9", "x9", "d" + std::to_string(nf++), o);
            }
            else if (isPointer(argType))
            {
                // Argument pointeur -> x{ni}
                emitLoadOperand(params[i], argType, cfg, "w9", "x" + std::to_string(ni++), "d9", o);
            }
            else
            {
                // Argument entier/char -> w{ni}
                emitLoadOperand(params[i], argType, cfg, "w" + std::to_string(ni++), "x9", "d9", o);
            }
        }

        // Branch with link: saute dans la fonction et sauvegarde l'adresse de retour dans lr.
        o << "    bl " << mangleSymbol(callee) << "\n";

        if (!dest.empty())
        {
            // Copie de la valeur de retour ABI vers la variable IR destination.
            Type destType = cfg->get_var_type(dest);
            const std::string dst = cfg->IR_reg_to_asm(dest);
            if (destType == Type::DOUBLE)
            {
                emitStoreToAddr("d0", dst, Type::DOUBLE, o);
            }
            else if (isPointer(destType))
            {
                emitStoreToAddr("x0", dst, destType, o);
            }
            else
            {
                emitStoreToAddr("w0", dst, destType, o);
            }
        }
        break;
    }

    case Operation::param:
    {
        // Récupération de paramètre formel à l'entrée d'une fonction
        // depuis les registres ABI vers la variable locale IR.
        int i = std::stoi(params[1].substr(1));
        if (t == Type::DOUBLE)
        {
            emitStoreToAddr("d" + std::to_string(i), L(0), Type::DOUBLE, o);
        }
        else if (isPointer(t))
        {
            emitStoreToAddr("x" + std::to_string(i), L(0), t, o);
        }
        else
        {
            emitStoreToAddr("w" + std::to_string(i), L(0), t, o);
        }
        break;
    }

    case Operation::addr_of:
    {
        // Opérateur '&': calcule l'adresse d'une variable locale/globale.
        const std::string addr = L(1);
        if (isLocalAddr(addr))
        {
            int off = parseLocalOffset(addr);
            // x0 = x29 +/- off : reconstitution d'une adresse de variable locale.
            if (off < 0)
            {
                o << "    sub x0, x29, #" << -off << "\n";
            }
            else if (off > 0)
            {
                o << "    add x0, x29, #" << off << "\n";
            }
            else
            {
                o << "    mov x0, x29\n";
            }
        }
        else
        {
            // x0 = adresse absolue d'un symbole global.
            emitLoadSymbolAddr(addr, "x0", o);
        }
        // Store de l'adresse calculée (qui est un pointeur) vers la destination IR.
        emitStoreToAddr("x0", L(0), cfg->get_var_type(params[0]), o);
        break;
    }

    case Operation::deref_read:
        // Lecture via pointeur: dst = *ptr
        // x0 <- ptr
        emitLoadOperand(params[1], Type::INT_PTR, cfg, "w0", "x0", "d0", o);
        if (t == Type::CHAR)
        {
            // w1 <- *(char*)x0 (sign-extend)
            o << "    ldrsb w1, [x0]\n";
            emitStoreToAddr("w1", L(0), Type::CHAR, o);
        }
        else if (t == Type::INT)
        {
            // w1 <- *(int*)x0
            o << "    ldr w1, [x0]\n";
            emitStoreToAddr("w1", L(0), Type::INT, o);
        }
        else if (t == Type::DOUBLE)
        {
            // d0 <- *(double*)x0
            o << "    ldr d0, [x0]\n";
            emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        }
        else
        {
            // x1 <- *(ptr*)x0
            o << "    ldr x1, [x0]\n";
            emitStoreToAddr("x1", L(0), t, o);
        }
        break;

    case Operation::deref_write:
        // Écriture via pointeur: *ptr = value
        // x0 <- ptr
        emitLoadOperand(params[0], Type::INT_PTR, cfg, "w0", "x0", "d0", o);
        if (t == Type::CHAR)
        {
            // w1 <- value puis *(char*)x0 = w1[7:0]
            emitLoadOperand(params[1], Type::CHAR, cfg, "w1", "x1", "d1", o);
            o << "    strb w1, [x0]\n";
        }
        else if (t == Type::INT)
        {
            // *(int*)x0 = w1
            emitLoadOperand(params[1], Type::INT, cfg, "w1", "x1", "d1", o);
            o << "    str w1, [x0]\n";
        }
        else if (t == Type::DOUBLE)
        {
            // *(double*)x0 = d1
            emitLoadOperand(params[1], Type::DOUBLE, cfg, "w1", "x1", "d1", o);
            o << "    str d1, [x0]\n";
        }
        else
        {
            // *(ptr*)x0 = x1
            emitLoadOperand(params[1], t, cfg, "w1", "x1", "d1", o);
            o << "    str x1, [x0]\n";
        }
        break;

    case Operation::array_addr:
    {
        Type elemType = pointedType(t);
        int elemSize = sizeOf(elemType == Type::VOID ? Type::INT_PTR : elemType);

        emitLoadOperand(params[1], cfg->get_var_type(params[1]), cfg, "w10", "x10", "d10", o);
        emitLoadOperand(params[2], Type::INT, cfg, "w11", "x11", "d11", o);
        o << "    sxtw x11, w11\n";

        if (elemSize == 1)
        {
            o << "    add x10, x10, x11\n";
        }
        else if (elemSize == 4)
        {
            o << "    add x10, x10, x11, lsl #2\n";
        }
        else if (elemSize == 8)
        {
            o << "    add x10, x10, x11, lsl #3\n";
        }
        else
        {
            emitLoadImm64("x12", static_cast<uint64_t>(elemSize), o);
            o << "    mul x11, x11, x12\n";
            o << "    add x10, x10, x11\n";
        }

        emitStoreToAddr("x10", L(0), t, o);
        break;
    }

    case Operation::array_read:
    {
        bool baseIsPointer = isPointer(cfg->get_var_type(params[1]));
        const std::string base = L(1);
        if (baseIsPointer)
        {
            emitLoadOperand(params[1], cfg->get_var_type(params[1]), cfg, "w10", "x10", "d10", o);
        }
        else if (isLocalAddr(base))
        {
            int off = parseLocalOffset(base);
            // x10 = adresse de base du tableau local
            if (off < 0)
                o << "    sub x10, x29, #" << -off << "\n";
            else if (off > 0)
                o << "    add x10, x29, #" << off << "\n";
            else
                o << "    mov x10, x29\n";
        }
        else
        {
            // x10 = adresse du tableau global
            emitLoadSymbolAddr(base, "x10", o);
        }

        // w11 = index; x11 = index signé étendu (pour adressage indexé 64 bits)
        emitLoadOperand(params[2], Type::INT, cfg, "w11", "x11", "d11", o);
        o << "    sxtw x11, w11\n";

        if (t == Type::CHAR)
        {
            o << "    ldrsb w12, [x10, x11]\n";
            emitStoreToAddr("w12", L(0), Type::CHAR, o);
        }
        else if (t == Type::INT)
        {
            o << "    ldr w12, [x10, x11, lsl #2]\n";
            emitStoreToAddr("w12", L(0), Type::INT, o);
        }
        else if (t == Type::DOUBLE)
        {
            o << "    ldr d0, [x10, x11, lsl #3]\n";
            emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        }
        else
        {
            o << "    ldr x12, [x10, x11, lsl #3]\n";
            emitStoreToAddr("x12", L(0), t, o);
        }
        break;
    }

    case Operation::array_write:
    {
        bool baseIsPointer = isPointer(cfg->get_var_type(params[0]));
        const std::string base = L(0);
        if (baseIsPointer)
        {
            emitLoadOperand(params[0], cfg->get_var_type(params[0]), cfg, "w10", "x10", "d10", o);
        }
        else if (isLocalAddr(base))
        {
            int off = parseLocalOffset(base);
            // x10 = base du tableau local
            if (off < 0)
                o << "    sub x10, x29, #" << -off << "\n";
            else if (off > 0)
                o << "    add x10, x29, #" << off << "\n";
            else
                o << "    mov x10, x29\n";
        }
        else
        {
            // x10 = base du tableau global
            emitLoadSymbolAddr(base, "x10", o);
        }

        // x11 porte l'index signé étendu.
        emitLoadOperand(params[1], Type::INT, cfg, "w11", "x11", "d11", o);
        o << "    sxtw x11, w11\n";

        if (t == Type::CHAR)
        {
            emitLoadOperand(params[2], Type::CHAR, cfg, "w12", "x12", "d12", o);
            o << "    strb w12, [x10, x11]\n";
        }
        else if (t == Type::INT)
        {
            emitLoadOperand(params[2], Type::INT, cfg, "w12", "x12", "d12", o);
            o << "    str w12, [x10, x11, lsl #2]\n";
        }
        else if (t == Type::DOUBLE)
        {
            emitLoadOperand(params[2], Type::DOUBLE, cfg, "w12", "x12", "d12", o);
            o << "    str d12, [x10, x11, lsl #3]\n";
        }
        else
        {
            emitLoadOperand(params[2], t, cfg, "w12", "x12", "d12", o);
            o << "    str x12, [x10, x11, lsl #3]\n";
        }
        break;
    }

    case Operation::int_to_double:
        // Conversion int -> double.
        emitLoadOperand(params[1], Type::INT, cfg, "w0", "x0", "d0", o);
        o << "    scvtf d0, w0\n";
        emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        break;

    case Operation::double_to_int:
        // Conversion double -> int (troncature vers zéro).
        emitLoadOperand(params[1], Type::DOUBLE, cfg, "w0", "x0", "d0", o);
        o << "    fcvtzs w0, d0\n";
        emitStoreToAddr("w0", L(0), Type::INT, o);
        break;

    case Operation::char_to_double:
        // Conversion char signé -> double.
        emitLoadOperand(params[1], Type::CHAR, cfg, "w0", "x0", "d0", o);
        o << "    scvtf d0, w0\n";
        emitStoreToAddr("d0", L(0), Type::DOUBLE, o);
        break;

    case Operation::char_to_int:
        // Conversion char signé -> int.
        emitLoadOperand(params[1], Type::CHAR, cfg, "w0", "x0", "d0", o);
        emitStoreToAddr("w0", L(0), Type::INT, o);
        break;
    }
}

void ARMBackend::emit_unconditional_jump(const std::string &label, std::ostream &o)
{
    // Saut inconditionnel vers un label de base-block.
    o << "    b " << label << "\n";
}

void ARMBackend::emit_conditional_branch(const std::string &test_addr,
                                         const std::string &true_label,
                                         const std::string &false_label,
                                         std::ostream &o)
{
    // if (test == 0) goto false_label; else goto true_label;
    emitLoadFromAddr(test_addr, Type::INT, "w0", o);
    o << "    cbz w0, " << false_label << "\n";
    o << "    b " << true_label << "\n";
}

void ARMBackend::emit_prologue(const std::string &funcName,
                               int frameSize,
                               std::ostream &o)
{
    // Prologue standard AArch64:
    // - sauvegarde fp/lr
    // - établit x29 comme frame pointer
    // - réserve la pile locale alignée 16 bytes
    const std::string sym = mangleSymbol(funcName);
    o << "    .globl " << sym << "\n";
    o << sym << ":\n";
    o << "    stp x29, x30, [sp, #-16]!\n";
    o << "    mov x29, sp\n";
    if (frameSize > 0)
    {
        int aligned = (frameSize + 15) & ~15;
        o << "    sub sp, sp, #" << aligned << "\n";
    }
}

void ARMBackend::emit_epilogue(std::ostream &o)
{
    // Épilogue symétrique du prologue.
    o << "    mov sp, x29\n";
    o << "    ldp x29, x30, [sp], #16\n";
    o << "    ret\n";
}

void ARMBackend::emit_global_decl(const std::string &name, Type t, int value, std::ostream &o)
{
    // Déclaration/initialisation de globale dans la section .data,
    // puis retour en section .text pour le code.
    const std::string sym = mangleSymbol(name);
    o << "    .globl " << sym << "\n";
    o << "    .data\n";
    o << sym << ":\n";
    if (t == Type::INT)
    {
        o << "    .long " << value << "\n";
    }
    else if (t == Type::CHAR)
    {
        o << "    .byte " << value << "\n";
    }
    else if (t == Type::DOUBLE)
    {
        double dval = value;
        uint64_t bits;
        std::memcpy(&bits, &dval, sizeof(bits));
        o << "    .quad " << bits << "\n";
    }
    else
    {
        o << "    .quad " << value << "\n";
    }
    o << "    .text\n";
}
