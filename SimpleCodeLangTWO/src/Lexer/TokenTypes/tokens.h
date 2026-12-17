#ifndef TOKENS_H
#define TOKENS_H

#include <string>
#include <cstdint>
#include <variant>

enum class TokenType {
    Using, Def, Return, Int,

    Ident, IntLiteral, String,

    LParen, RParen, LBrace, RBrace,
    Comma, Semicolon,
    Arrow,
    Star, Minus,

    EndOfFile,
    Invalid
};

// Returns the TokenType as a string
// Pass the TokenType not the Token
inline std::string tokenTypeToString(const TokenType type) {
    switch (type) {

    case TokenType::Using:      return "Using";
    case TokenType::Def:        return "Def";
    case TokenType::Return:     return "Return";
    case TokenType::Int:        return "Int";


    case TokenType::Ident:      return "Ident";
    case TokenType::IntLiteral: return "IntLiteral";
    case TokenType::String:     return "String";


    case TokenType::LParen:     return "LParen";
    case TokenType::RParen:     return "RParen";
    case TokenType::LBrace:     return "LBrace";
    case TokenType::RBrace:     return "RBrace";
    case TokenType::Comma:      return "Comma";
    case TokenType::Semicolon:  return "Semicolon";
    case TokenType::Arrow:      return "Arrow";
    case TokenType::Star:       return "Star";
    case TokenType::Minus:      return "Minus";


    case TokenType::EndOfFile:  return "EndOfFile";
    case TokenType::Invalid:    return "Invalid";
    }
    return "Unknown";
}

struct Token {
	TokenType type;
	std::string lexeme;
	std::variant<std::monostate, std::string, int64_t> value;
	int line;
	int column;
};

#endif