#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <string>

double ResolveExpression(const std::string& Expression);
void MountExpression(std::string String);
void AddExpressionToVector();
void ClearCurrentExpression();
void BeginResolveExpression();

std::string GetCurrentExpression();
void SetCurrentExpression(std::string Expr);

#endif
