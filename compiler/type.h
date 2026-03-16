#pragma once

/**
 * Types supported by the compiler.
 * Only the types that appear in the grammar need to be listed here.
 */
enum class Type {
    INT,    ///< 32-bit signed integer  (int)
    CHAR,   ///< 8-bit character        (char)
    VOID,   ///< used for procedures / return-less contexts
    DOUBLE, ///< 64-bit floating point  (double)
};

inline Type type_conversion(Type left, Type right) {
    if (left == Type::DOUBLE || right == Type::DOUBLE) {
        return Type::DOUBLE;
    }
    if (left == Type::INT || right == Type::INT) {
        return Type::INT;
    }
    return Type::CHAR;
}

inline bool canConvertImplicitly(Type from, Type to) {
    if (from == to) return true;
    if (from == Type::VOID || to == Type::VOID) return false;
    return true;
}

inline std::string typeToString(Type t) {
    switch (t) {
        case Type::INT: return "int";
        case Type::CHAR: return "char";
        case Type::DOUBLE: return "double";
        case Type::VOID: return "void";
    }
    return "unknown";
}