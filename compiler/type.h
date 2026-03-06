#pragma once

/**
 * Types supported by the compiler.
 * Only the types that appear in the grammar need to be listed here.
 */
enum class Type {
    INT,    ///< 32-bit signed integer  (int)
    CHAR,   ///< 8-bit character        (char)
    VOID,   ///< used for procedures / return-less contexts
};
