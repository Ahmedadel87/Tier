#pragma once

#include <unordered_set>
#include "Token.hpp"

using namespace Token;
using enum TokenType;

enum class TypeGroup {
    Integer,
    UnsignedInteger,
    Float,
    Numeric,
    String,
    Invalid
};

constexpr std::string TypeGroupStringify(TypeGroup group)
{
    using enum TypeGroup;

    switch (group)
    {
        case Integer: return "<Integer>";
        case UnsignedInteger: return "<Unsigned Integer>";
        case Float: return "<Float>";
        case Numeric: return "<Numeric>";
        case String: return "<String>";
        case Invalid: return "<Invalid>";
    }
}

//* currently static, but in future should be dynamic (language feature)
constexpr Token::TokenType TypeGroupDefault(TypeGroup group)
{
    using enum TypeGroup;

    switch (group)
    {
        case Integer: return Token::TokenType::I32;
        case UnsignedInteger: return Token::TokenType::U32;
        case Float: return Token::TokenType::F32;
        case Numeric: return Token::TokenType::F64; //* to be decided
        case String: return Token::TokenType::STR;
        case Invalid: return Token::TokenType::Null;
    }
}

const std::unordered_set<TokenType> Integers = {
    I8,
    I16,
    I32,
    I64,
    U8,
    U16,
    U32,
    U64
};

const std::unordered_set<TokenType> UnsignedIntegers = {
    U8,
    U16,
    U32,
    U64
};

const std::unordered_set<TokenType> Floats = {
    F32,
    F64
};

const std::unordered_set<TokenType> Numeric = [] {
    auto numeric = Integers;

    numeric.insert(Floats.begin(), Floats.end());

    return numeric;
}();

const std::unordered_set<TokenType> Strings = {
    STR
};

inline TypeGroup getTypeGroup(TokenType tok){
    if(Integers.contains(tok))
        return TypeGroup::Integer;

    if(UnsignedIntegers.contains(tok))
        return TypeGroup::UnsignedInteger;

    if(Floats.contains(tok))
        return TypeGroup::Float;

    if(Strings.contains(tok))
        return TypeGroup::String;

    return TypeGroup::Invalid;
}

inline TypeGroup matchGroups(TypeGroup first, TypeGroup second){
    if(first == second)
        return first;

    if(first == TypeGroup::Integer || first == TypeGroup::UnsignedInteger){
        if(second == TypeGroup::Integer || second == TypeGroup::UnsignedInteger)
            return TypeGroup::Integer;

        if(second == TypeGroup::Float)
            return TypeGroup::Float;

        return TypeGroup::Invalid;
    }

    if(first == TypeGroup::Float){
        if(second == TypeGroup::Integer || second == TypeGroup::UnsignedInteger)
            return TypeGroup::Float;

        return TypeGroup::Invalid;
    }

    return TypeGroup::Invalid; //! currently where string + (non_string) lands
}