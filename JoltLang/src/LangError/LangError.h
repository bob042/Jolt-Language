#ifndef LANGERROR_H
#define LANGERROR_H

#include <stdexcept>

inline const char* lexErrorToString(LexError e) {
	switch (e) {
	case LexError::None:               return "None";
	case LexError::UnexpectedChar:     return "unexpected character";
	case LexError::IntOutOfRange:      return "too big integer; use signed 64-bits integers";
	case LexError::UnterminatedString: return "unterminated string; did you forget to close the string?";
	case LexError::InvalidEscape:      return "invalid escape";
	default:	                       return "erro desconhecido";
	}
}

class LangError : public std::runtime_error {
public:
	LangError(const std::string& message, int line, int column)
		: std::runtime_error(message), line_(line), column_(column) {};
	
	int line() const { return line_; }
	int column() const { return column_; }

private:
	int line_;
	int column_;
};

#endif
