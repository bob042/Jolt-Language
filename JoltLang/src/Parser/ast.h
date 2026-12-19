#ifndef AST_H
#define AST_H

#include <cstdint>
#include <string>
#include <memory>

#include "../Lexer/TokenTypes/tokens.h"

class Expr {
public:
	virtual ~Expr() = default;
};

class IntExpr : public Expr {
public:
	IntExpr(int64_t v, int l, int c) 
		: line(l), value(v), column(c) {};

	int line;
	int column;
	int64_t value;
};

class StringExpr : public Expr {
public:
	StringExpr(const std::string& v, int l, int c) 
		: value(v), line(l), column(c) {};

	std::string value;
	int line;
	int column;
};

class UnaryExpr : public Expr {
public: 
	UnaryExpr(TokenType o, std::unique_ptr<Expr> oper, int l, int c)
		: op(o), operand(std::move(oper)), line(l), column(c) {}
	TokenType op;
	std::unique_ptr<Expr> operand;
	int line;
	int column;
};

class BoolExpr : public Expr {
public:

	BoolExpr(bool v, int l, int c) :
		value(v), line(l), column(c) {};

	bool value;
	int line;
	int column;
};

#endif
