#include "solver.h"
#include "printer.h"

#include <algorithm>


State_variables::State_variables(float a, float b, int n, std::vector<float>& x0)
    : n(n),
    n_var(x0.size()),
    t(std::vector <float>(n, 0)),
    x(std::vector <std::vector<float>>(n_var, std::vector<float>(n, 0)))
{
    for (int i = 0; i < n; ++i)
        this->t[i] = a + i * (b - a) / n;
    t[0] = a;
    t[n - 1] = b;
    for (int i = 0; i < n_var; ++i)
        this->x[i][0] = x0[i];
}

void State_variables::write(int j, std::vector <float>& x_cur)
{
    for (int i = 0; i < this->n_var; ++i)
        this->x[i][j] = x_cur[i];
}

const std::vector <float>& State_variables::operator[](int i) const
{
    return this->x[i];
}
