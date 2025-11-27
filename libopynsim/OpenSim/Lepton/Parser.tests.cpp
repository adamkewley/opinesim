#include "Parser.h"

#include <OpenSim/Lepton/ParsedExpression.h>

#include <gtest/gtest.h>

#include <cmath>

using namespace std;

TEST(Lepton, works)
{
    double value = Lepton::Parser::parse("sqrt(9)-1").evaluate();
    ASSERT_LT(fabs(value-2.), 1E-7);
    map<string, double> variables;
    variables.insert(pair<string, double>("x", 9.0));
    value = Lepton::Parser::parse("sqrt(x)-1").evaluate(variables);
    ASSERT_LT(fabs(value-2.), 1E-7);
    ASSERT_NO_THROW(Lepton::Parser::parse("state.muscle1.activation^2"));
}
