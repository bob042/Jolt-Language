#include <iostream>
#include <string>
#include <stdexcept>

#include "src/Lexer/lexer.h"
#include "src/Lexer/TokenTypes/tokens.h"
#include "src/LangError/LangError.h"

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
    try {
        Lexer lexer("def main -> int { return 0; }");

        while (true) {
            int oldLine = lexer.line(), oldColumn = lexer.column();
            Token t = lexer.nextToken();
            TokenType type = t.type;

            if (t.errType != LexError::None) {
                throw LangError(lexErrorToString(t.errType), t.line, t.column);
                break;
            }

            std::cout << t.lexeme << " - " << valueToString(t) << " - " << tokenTypeToString(type) << '\n';

            if (t.type == TokenType::EndOfFile) break;
        }
    }
    catch (const LangError& e) {
        std::cerr << "main.jt: " << e.line() << ":" << e.column() << ": gave an error: " << e.what();
        return 1;
    }

	return 0;
}