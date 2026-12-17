#include <iostream>
#include <string>

#include "src/Lexer/lexer.h"
#include "src/Lexer/TokenTypes/tokens.h"

std::string valueToString(const Token& t) {
    return std::visit([](const auto& v) -> std::string {
        using T = std::decay_t<decltype(v)>;
        if constexpr (std::is_same_v<T, std::monostate>) {
            return "empty";
        }
        else if constexpr (std::is_same_v<T, std::string>) {
            return v;
        }
        else {   // int64_t
            return std::to_string(v);
        }
        }, t.value);
}

int main() {
	Lexer lexer("50 * 10");

	while (!lexer.atEnd()) {
		int line = lexer.line(), column = lexer.column();
		Token t = lexer.nextToken();
        TokenType type = t.type;

        std::cout << t.lexeme << " - " << valueToString(t) << " - " << tokenTypeToString(type) << '\n';

	}

	return 0;
}