/**
 * @file type.h
 * @brief Type system definitions for the ifcc compiler
 * @details Defines all supported data types in the compiler including integers,
 *          characters, doubles, and pointer types. Provides utility functions
 *          for type conversions, size calculations, and type checking.
 * @author PLD-COMP Project
 */

#pragma once
#include <string>

/**
 * @enum Type
 * @brief Enumeration of all supported type values in the compiler
 */
enum class Type {
    INT,        ///< 32-bit signed integer (int)
    CHAR,       ///< 8-bit signed character (char)
    VOID,       ///< Void type for procedures and return-less contexts
    DOUBLE,     ///< 64-bit floating point number (double)
    INT_PTR,    ///< Pointer to integer (int*) - 8 bytes on x86-64
    CHAR_PTR,   ///< Pointer to character (char*) - 8 bytes on x86-64
    INT_PTR_PTR,  ///< Pointer to pointer to integer (int**)
    CHAR_PTR_PTR, ///< Pointer to pointer to character (char**)
};

/**
 * @brief Get the size in bytes of a given type
 * @param t The type to query
 * @return Size in bytes: INT=4, CHAR=1, DOUBLE=8, pointers=8, VOID=0
 */
inline int sizeOf(Type t) {
    switch (t) {
        case Type::INT:      return 4;
        case Type::CHAR:     return 1;
        case Type::DOUBLE:   return 8;
        case Type::INT_PTR:
        case Type::CHAR_PTR:
        case Type::INT_PTR_PTR:
        case Type::CHAR_PTR_PTR: return 8;
        case Type::VOID:     return 0;
    }
    return 4;
}

/**
 * @brief Check if a type is a pointer type
 * @param t The type to check
 * @return true if t is INT_PTR or CHAR_PTR, false otherwise
 */
inline bool isPointer(Type t) {
    return t == Type::INT_PTR || t == Type::CHAR_PTR ||
           t == Type::INT_PTR_PTR || t == Type::CHAR_PTR_PTR;
}

/**
 * @brief Get the base type that a pointer type points to
 * @param t A pointer type
 * @return The pointed-to type: INT for INT_PTR, CHAR for CHAR_PTR, VOID otherwise
 */
inline Type pointedType(Type t) {
    switch (t) {
        case Type::INT_PTR:  return Type::INT;
        case Type::CHAR_PTR: return Type::CHAR;
        case Type::INT_PTR_PTR: return Type::INT_PTR;
        case Type::CHAR_PTR_PTR: return Type::CHAR_PTR;
        default:             return Type::VOID;
    }
}

/**
 * @brief Get the pointer-to version of a base type
 * @param t A base type (INT or CHAR)
 * @return The corresponding pointer type (INT_PTR or CHAR_PTR), or VOID if not applicable
 */
inline Type pointerTo(Type t) {
    switch (t) {
        case Type::INT:  return Type::INT_PTR;
        case Type::CHAR: return Type::CHAR_PTR;
        case Type::INT_PTR: return Type::INT_PTR_PTR;
        case Type::CHAR_PTR: return Type::CHAR_PTR_PTR;
        default:         return Type::VOID;
    }
}

/**
 * @brief Determine the result type of a binary operation on two types
 * @param left The left operand type
 * @param right The right operand type
 * @return The resulting type following C conversion rules
 */
inline Type type_conversion(Type left, Type right) {
    if (left == Type::DOUBLE || right == Type::DOUBLE) {
        return Type::DOUBLE;
    }
    if (left == Type::INT || right == Type::INT) {
        return Type::INT;
    }
    return Type::CHAR;
}

/**
 * @brief Check if implicit type conversion is allowed between two types
 * @param from The source type
 * @param to The destination type
 * @return true if conversion is allowed, false if impossible
 */
inline bool canConvertImplicitly(Type from, Type to, bool isZeroLiteral = false) {
    if (from == to) return true;
    if (from == Type::VOID || to == Type::VOID) return false;

    //Aucune conversion implicite sur les pointeurs
    if (isPointer(from) && !isPointer(to)) return false;
    if (!isPointer(from) && isPointer(to)) {
        if (from == Type::INT && isZeroLiteral) return true;  // NULL
        return false;
    }
    if (isPointer(from) && isPointer(to) && from != to) return false;

    return true;
}


/**
 * @brief Convert a Type enum value to its string representation
 * @param t The type to convert
 * @return String representation: "int", "char", "double", "int*", "char*", "void", or "unknown"
 */
inline std::string typeToString(Type t) {
    switch (t) {
        case Type::INT: return "int";
        case Type::CHAR: return "char";
        case Type::DOUBLE: return "double";
        case Type::INT_PTR: return "int*";
        case Type::CHAR_PTR: return "char*";
        case Type::INT_PTR_PTR: return "int**";
        case Type::CHAR_PTR_PTR: return "char**";
        case Type::VOID: return "void";
    }
    return "unknown";
}

/**
 * @brief Check if a type is an integer type
 * @param t The type to check
 * @return true if t is INT or CHAR (integer types), false otherwise
 */
inline bool isIntegerType(Type t) {
    return t == Type::INT || t == Type::CHAR;
}
