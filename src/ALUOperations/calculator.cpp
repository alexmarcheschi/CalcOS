#include <Arduino.h>

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <string>

#include "Display/display.h"
#include "operations.h"
#include "math_constants.h"

#include "../RAM/temp_memory.h"
#include "../HUD/menu_sections.h"

using namespace std;

string CurrentExpression;
bool ClearOnNextInput = false;
bool CalcError = false;

namespace {

class ExpressionParser {
public:
    explicit ExpressionParser(const string& expression, double xValue = 0.0, bool hasX = false)
        : expression_(expression), position_(0), failed_(false), xValue_(xValue), hasX_(hasX) {}

    double Parse() {
        double value = ParseAdditive();
        SkipWhitespace();
        if (position_ != expression_.length()) {
            failed_ = true;
        }
        return value;
    }

    bool Failed() const { return failed_; }

private:
    const string& expression_;
    size_t position_;
    bool failed_;
    double xValue_;
    bool hasX_;

    void SkipWhitespace() {
        while (position_ < expression_.length() &&
               isspace(static_cast<unsigned char>(expression_[position_]))) {
            ++position_;
        }
    }

    bool Consume(char expected) {
        SkipWhitespace();
        if (position_ < expression_.length() && expression_[position_] == expected) {
            ++position_;
            return true;
        }
        return false;
    }

    double ParseAdditive() {
        double value = ParseMultiplicative();
        while (!failed_) {
            if (Consume('+')) {
                value += ParseMultiplicative();
            } else if (Consume('-')) {
                value -= ParseMultiplicative();
            } else {
                break;
            }
            CheckFinite(value);
        }
        return value;
    }

    double ParseMultiplicative() {
        double value = ParseUnary();
        while (!failed_) {
            if (Consume('*')) {
                value *= ParseUnary();
            } else if (Consume('/')) {
                double divisor = ParseUnary();
                if (divisor == 0.0) {
                    failed_ = true;
                    return 0.0;
                }
                value /= divisor;
            } else {
                SkipWhitespace();
                if (StartsImplicitFactor()) {
                    value *= ParseUnary();
                } else {
                    break;
                }
            }
            CheckFinite(value);
        }
        return value;
    }

    bool StartsImplicitFactor() const {
        if (position_ >= expression_.length()) return false;
        const unsigned char next = static_cast<unsigned char>(expression_[position_]);
        return next == '(' || isalpha(next);
    }

    double ParseUnary() {
        if (Consume('+')) return ParseUnary();
        if (Consume('-')) return -ParseUnary();
        return ParsePower();
    }

    double ParseFunctionArgument() {
        if (Consume('+')) return ParseFunctionArgument();
        if (Consume('-')) return -ParseFunctionArgument();
        return ParsePrimary();
    }

    double ParsePower() {
        double value = ParsePrimary();
        if (!failed_ && Consume('^')) {
            const double exponent = ParseUnary();
            value = Power(static_cast<float>(value), static_cast<float>(exponent));
            CheckFinite(value);
        }
        return value;
    }

    double ParsePrimary() {
        SkipWhitespace();
        if (position_ >= expression_.length()) {
            failed_ = true;
            return 0.0;
        }

        if (Consume('(')) {
            double value = ParseAdditive();
            if (!Consume(')')) failed_ = true;
            return value;
        }

        const unsigned char current = static_cast<unsigned char>(expression_[position_]);
        if (isdigit(current) || current == '.') return ParseNumber();
        if (isalpha(current)) return ParseIdentifier();

        failed_ = true;
        return 0.0;
    }

    double ParseNumber() {
        const char* start = expression_.c_str() + position_;
        char* end = NULL;
        const double value = strtod(start, &end);
        if (end == start) {
            failed_ = true;
            return 0.0;
        }
        position_ += static_cast<size_t>(end - start);
        CheckFinite(value);
        return value;
    }

    string ParseName() {
        const size_t start = position_;
        while (position_ < expression_.length() &&
               isalpha(static_cast<unsigned char>(expression_[position_]))) {
            ++position_;
        }
        string name = expression_.substr(start, position_ - start);
        for (size_t i = 0; i < name.length(); ++i) {
            name[i] = static_cast<char>(tolower(static_cast<unsigned char>(name[i])));
        }
        return name;
    }

    double ParseIdentifier() {
        const string name = ParseName();
        if (name == "ans") return GetLatestAnswer();
        if (name == "pi") return Pi();
        if (name == "e") return e();

        if (name == "x") {
            if (!hasX_) failed_ = true;
            return xValue_;
        }

        const bool parenthesized = Consume('(');
        if ((name == "int" || name == "integral") && parenthesized) {
            return ParseDefiniteIntegral();
        }
        double argument = 0.0;
        double secondArgument = 10.0;

        if (parenthesized) {
            argument = ParseAdditive();
            if (name == "log" && Consume(',')) {
                secondArgument = ParseAdditive();
            }
            if (!Consume(')')) failed_ = true;
        } else {
            argument = ParseFunctionArgument();
        }

        if (failed_) return 0.0;

        double result;
        if (name == "sin") result = Sin(static_cast<float>(argument));
        else if (name == "cos") result = Cos(static_cast<float>(argument));
        else if (name == "tg" || name == "tan") result = Tg(static_cast<float>(argument));
        else if (name == "asin") result = std::asin(argument) * 180.0 / Pi();
        else if (name == "acos") result = std::acos(argument) * 180.0 / Pi();
        else if (name == "atan") result = std::atan(argument) * 180.0 / Pi();
        else if (name == "exp") result = std::exp(argument);
        else if (name == "sqrt") result = SquareRoot(static_cast<float>(argument));
        else if (name == "ln") result = Ln(static_cast<float>(argument));
        else if (name == "log") result = Log(static_cast<float>(argument), static_cast<float>(secondArgument));
        else {
            failed_ = true;
            return 0.0;
        }

        CheckFinite(result);
        return result;
    }

    double ParseDefiniteIntegral() {
        const size_t integrandStart = position_;
        size_t firstComma = string::npos;
        size_t secondComma = string::npos;
        int nestedParentheses = 0;

        for (size_t i = position_; i < expression_.size(); ++i) {
            const char c = expression_[i];
            if (c == '(') ++nestedParentheses;
            else if (c == ')') {
                if (nestedParentheses == 0) {
                    failed_ = true;
                    return 0.0;
                }
                --nestedParentheses;
            } else if (c == ',' && nestedParentheses == 0) {
                if (firstComma == string::npos) firstComma = i;
                else {
                    secondComma = i;
                    break;
                }
            }
        }

        if (firstComma == string::npos || secondComma == string::npos) {
            failed_ = true;
            return 0.0;
        }

        const string integrand = expression_.substr(integrandStart, firstComma - integrandStart);
        const string lowerText = expression_.substr(firstComma + 1, secondComma - firstComma - 1);
        size_t closingParen = secondComma + 1;
        nestedParentheses = 0;
        for (; closingParen < expression_.size(); ++closingParen) {
            if (expression_[closingParen] == '(') ++nestedParentheses;
            else if (expression_[closingParen] == ')') {
                if (nestedParentheses == 0) break;
                --nestedParentheses;
            }
        }
        if (closingParen >= expression_.size()) {
            failed_ = true;
            return 0.0;
        }

        const string upperText = expression_.substr(secondComma + 1, closingParen - secondComma - 1);
        ExpressionParser lowerParser(lowerText, xValue_, hasX_);
        ExpressionParser upperParser(upperText, xValue_, hasX_);
        const double lower = lowerParser.Parse();
        const double upper = upperParser.Parse();
        if (lowerParser.Failed() || upperParser.Failed() || integrand.empty()) {
            failed_ = true;
            return 0.0;
        }

        position_ = closingParen + 1;
        const double interval = upper - lower;
        if (interval == 0.0) return 0.0;

        const int subdivisions = 128;
        const double step = interval / subdivisions;
        double sum = 0.0;
        for (int i = 0; i <= subdivisions; ++i) {
            const double x = lower + step * i;
            ExpressionParser sampleParser(integrand, x, true);
            const double sample = sampleParser.Parse();
            if (sampleParser.Failed() || !std::isfinite(sample)) {
                failed_ = true;
                return 0.0;
            }
            const int weight = (i == 0 || i == subdivisions) ? 1 : (i % 2 == 0 ? 2 : 4);
            sum += weight * sample;
        }

        const double result = sum * step / 3.0;
        CheckFinite(result);
        return result;
    }

    void CheckFinite(double value) {
        if (!std::isfinite(value)) failed_ = true;
    }
};

} // namespace

void AddExpressionToVector() {
    if (!CurrentExpression.empty()) AddOperationDisplayed(CurrentExpression);
}

void ClearCurrentExpression() {
    CurrentExpression.clear();
}

void SetCurrentExpression(string expression) {
    CurrentExpression = expression;
}

string GetCurrentExpression() {
    return CurrentExpression;
}

double ResolveExpression(const string& expression) {
    CalcError = false;
    if (expression.empty()) {
        CalcError = true;
        return 0.0;
    }

    ExpressionParser parser(expression);
    const double result = parser.Parse();
    if (parser.Failed() || !std::isfinite(result)) {
        CalcError = true;
        return 0.0;
    }
    return result;
}

void BeginResolveExpression() {
    const double result = ResolveExpression(CurrentExpression);

    if (CalcError) {
        CalculatorModePrintResult("Errore");
        Serial.println("Errore di calcolo o sintassi.");
        ClearOnNextInput = true;
        return;
    }

    float resultForDisplay = static_cast<float>(result);
    if (fabsf(resultForDisplay) < 0.0000005f) resultForDisplay = 0.0f;
    String arduinoString(resultForDisplay, 6);
    while (arduinoString.endsWith("0")) arduinoString.remove(arduinoString.length() - 1);
    if (arduinoString.endsWith(".")) arduinoString.remove(arduinoString.length() - 1);

    const string stringResult = arduinoString.c_str();
    SetLatestAnswer(resultForDisplay);
    CalculatorModePrintResult(stringResult);
    Serial.print("Risultato: ");
    Serial.println(stringResult.c_str());

    ClearOnNextInput = true;
}

void MountExpression(string token) {
    if (ClearOnNextInput) {
        ClearOnNextInput = false;
        if (token == "+" || token == "-" || token == "*" || token == "/" ||
            token == "^" || token == "^2") {
            CurrentExpression = "ANS" + token;
        } else {
            CurrentExpression = token;
        }
    } else {
        if (!CurrentExpression.empty() && !token.empty() &&
            isalpha(static_cast<unsigned char>(CurrentExpression.back())) &&
            isalpha(static_cast<unsigned char>(token[0]))) {
            CurrentExpression += ' ';
        }
        CurrentExpression.append(token);
    }

    CalculatorModePrint(CurrentExpression);
    Serial.print("Espressione: ");
    Serial.println(CurrentExpression.c_str());
}
