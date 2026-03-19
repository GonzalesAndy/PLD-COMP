#pragma once
#include <string>

/**
 * Types supported by the compiler.
 * Only the types that appear in the grammar need to be listed here.
 */
enum class Type {
    INT,        ///< 32-bit signed integer  (int)
    CHAR,       ///< 8-bit character        (char)
    VOID,       ///< used for procedures / return-less contexts
    DOUBLE,     ///< 64-bit floating point  (double)
    INT_PTR,    ///< pointer to int         (int*)   — 8 bytes on x86-64
    CHAR_PTR,   ///< pointer to char        (char*)  — 8 bytes on x86-64
};

/** Return the size in bytes of a type (used for stack allocation). */
inline int sizeOf(Type t) {
    switch (t) {
        case Type::INT:      return 4;
        case Type::CHAR:     return 1;
        case Type::DOUBLE:   return 8;
        case Type::INT_PTR:
        case Type::CHAR_PTR: return 8;
        case Type::VOID:     return 0;
    }
    return 4;
}

/** Check whether a type is a pointer type. */
inline bool isPointer(Type t) {
    return t == Type::INT_PTR || t == Type::CHAR_PTR;
}

/** Return the type that a pointer points to (for dereferencing and pointer arithmetic). */
inline Type pointedType(Type t) {
    switch (t) {
        case Type::INT_PTR:  return Type::INT;
        case Type::CHAR_PTR: return Type::CHAR;
        default:             return Type::VOID;
    }
}

/** Return the pointer-to version of a base type (for & operator). */
inline Type pointerTo(Type t) {
    switch (t) {
        case Type::INT:  return Type::INT_PTR;
        case Type::CHAR: return Type::CHAR_PTR;
        default:         return Type::VOID;
    }
}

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
        case Type::INT_PTR: return "int*";
        case Type::CHAR_PTR: return "char*";
        case Type::VOID: return "void";
    }
    return "unknown";
}

inline bool isIntegerType(Type t) {
    return t == Type::INT || t == Type::CHAR;
}
