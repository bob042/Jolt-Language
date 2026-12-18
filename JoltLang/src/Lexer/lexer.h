#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <iostream>
#include <cstdint>
#include <variant>
#include <cctype>
#include <stdexcept>
#include <unordered_map>

#include "TokenTypes/tokens.h"
#include "../LangError/LangError.h"

inline const std::unordered_map<std::string, TokenType> keywords = {
	{ "using", TokenType::Using },
	{ "def", TokenType::Def },
	{ "return", TokenType::Return },
	{ "int", TokenType::Int }
};

// Creates a token and returns it
// It is not used by the lexer at this moment, maybe this will be useful?
inline Token createToken(TokenType type, LexError errLex ,std::string lexeme, std::variant<std::monostate,
	std::string, int64_t> value, int line, int column) {

	Token t(type, errLex, lexeme, value, line, column);
	return t;
}

// Assigns the corret token value based on the TokenType
// Correct use:
// First assign the lexeme to the Token, then call this function.
// Pay attention that if you are assigning a value to a string Token but didn't gave a strValue then it will
// return a Invalid type and will give a unknown error
inline void assignCorretTokenValue(Token& t, const std::string& strValue = "") {
	switch (t.type) {
	case TokenType::Invalid:
		t.value = t.lexeme;
		break;
	case TokenType::Ident:
		t.value = t.lexeme;
		break;
	case TokenType::IntLiteral:
		try {
			t.value = std::stoll(t.lexeme);
		}
		catch (const std::out_of_range&) {
			t.value = t.lexeme;
			t.type = TokenType::Invalid;
			t.errType = LexError::IntOutOfRange;
		}
		break;
	case TokenType::String:
		t.value = strValue;
		break;
	default:
		break;
	}
}

// The lexer class. Is the heart of the lexer file, for it to work you need to initialize it with the Jolt source code
class Lexer {
public:
	explicit Lexer(std::string source) {
		src_ = std::move(source);
	}

	char peek() const { return pos_ < src_.size() ? src_[pos_] : '\n'; }

	char advance() {
		char c = src_[pos_++];
		if (c == '\n') {
			line_ += 1;
			column_ = 1;
		}
		else {
			column_ += 1;
		}
		return c;
	}

	char getChar() {
		return src_[pos_];
	}

	// Fills the line and col token param
	void fillTokenWithBasicInfo(Token &t, int line, int col) {
		t.line = line;
		t.column = col;
	}

	Token nextToken() {
		Token t;

		// Pula espaços ou fim de linha/quebra de linha
		while (peek() == '\n' || peek() == ' ' || peek() == '\r' || peek() == '\t') {
			if (pos_ >= src_.size()) {
				break;
			}

			advance();
		}

		// retorna o Token EOF se estiver no fim do arquivo
		if (atEnd()) {
			t.column = column_;
			t.line = line_;
			t.type = TokenType::EndOfFile;
			t.lexeme = "";

			return t;
		}

		int col = column_;
		int line = line_;

		char cht = advance();
		std::string lexeme(1, cht);

		TokenType type = TokenType::Invalid;
		LexError errLex = LexError::None;
		std::string strContent;

		// I think everyone can understand this part, but the first if is for the numbers, second for the 
		// main keywords ( def, main, etc ), the third if is for the strings and the else is for anything else,
		// like {, (, comma, semicolons, etc
		if (std::isdigit(static_cast<unsigned char>(cht))) {
			type = TokenType::IntLiteral;
			while (std::isdigit(static_cast<unsigned char>(peek()))) {
				lexeme += advance();
			}
		}
		else if (std::isalpha(static_cast<unsigned char>(cht)) || cht == '_') {
			while (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_') {
				lexeme += advance();
			}

			type = TokenType::Ident;

			auto it = keywords.find(lexeme);
			if (it != keywords.end()) {
				type = it->second;
				t.value = lexeme;
			}
		}
		else if (cht == '"') {
			type = TokenType::String;
			while (peek() != '"' && !atEnd()) {
				char c = advance();
				lexeme += c;
				if (c == '\\') {
					char next = advance();
					lexeme += next;
					switch (next) {
					case 'n': strContent += "\n"; break;
					case '\\': strContent += "\\"; break;
					case '"': strContent += "\""; break;
					case 't': strContent += "\t"; break;
					default: errLex = LexError::InvalidEscape;
					}
				}
				else {
					strContent += c;
				}
			}
			if (!atEnd() && peek() == '"') {
				lexeme += advance();
			}
			else {
				type = TokenType::Invalid;
				errLex = LexError::UnterminatedString;
			}
		}
		else {
			switch (cht) {
			case '(':type = TokenType::LParen; break;
			case ')':type = TokenType::RParen; break;
			case '{':type = TokenType::LBrace; break;
			case '}':type = TokenType::RBrace; break;
			case ';':type = TokenType::Semicolon; break;
			case ',':type = TokenType::Comma; break;
			case '*':type = TokenType::Star; break;
			case '-':
				if (peek() == '>') {
					type = TokenType::Arrow;
					lexeme += '>';
					advance();
					break;
				}
				type = TokenType::Minus;
				break;
			default: type = TokenType::Invalid; errLex = LexError::UnexpectedChar;
			}
		}

		fillTokenWithBasicInfo(t, line, col);
		t.type = type;
		t.lexeme = lexeme;
		t.errType = errLex;

		assignCorretTokenValue(t, strContent);

		return t;
	}

	int line() { return line_; }
	int column() { return column_; }
	bool atEnd() { return pos_ >= src_.size(); }
private:
	std::string src_;
	int line_ = 1;
	int column_ = 1;
	size_t pos_ = 0;
};

#endif
