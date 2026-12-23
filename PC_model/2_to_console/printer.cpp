#define HEIGHT_MAX 64
#define WIDTH_MAX 128
#define HEIGHT_PLOT 50
#define WIDTH_PLOT 100
#define MAX_TEMP 500
#define MAX_TIME 200
#define HPX (MAX_TEMP/HEIGHT_PLOT)
#define WPX (MAX_TIME/WIDTH_PLOT)

#include "printer.h"

#include <cmath>
#include <iostream>


Plot::Plot()
{
    data = std::vector<float>(WIDTH_PLOT, 0);
}


bool Plot::add_x(float x, float t)
{
    if (t - this->last_updated >= WPX)
    {
        if (this->n_cur < WIDTH_PLOT)
            this->data[n_cur] = x;
        else
        {
            for (int i = 0; i < WIDTH_PLOT - 1; ++i)
                this->data[i] = this->data[i + 1];
            this->data[WIDTH_PLOT - 1] = x;
        }
        ++this->n_cur;
        this->last_updated = t;
        return 1;
    }
    return 0;
}

std::vector<std::vector<bool>> Plot::plot()
{
    std::vector<std::vector<bool>> screen
        = std::vector<std::vector<bool>>(HEIGHT_PLOT, std::vector<bool>(WIDTH_PLOT, 0));
    for (int w = 0; w < std::min(this->n_cur, WIDTH_PLOT); ++w)
    {
        int h = round(this->data[w] / HPX);
        screen[std::min(HEIGHT_PLOT - 1, h)][w] = 1;
    }
    return screen;
}


void print_to_cmd(Plot& plot)
{
    std::vector<std::vector<bool>> screen = plot.plot();

    system("cls");
    std::cout << '+';
    for (int i = 0; i < WIDTH_MAX; ++i)
        std::cout << '-';
    std::cout << '+' << std::endl;
    for (int i = 0; i < (HEIGHT_MAX - HEIGHT_PLOT) / 2; ++i)
    {
        std::cout << '|';
        for (int j = 0; j < WIDTH_MAX; ++j)
            std::cout << ' ';
        std::cout << '|' << std::endl;
    }
    for (int h = 0; h < HEIGHT_PLOT; ++h)
    {
        std::cout << '|';
        for (int i = 0; i < (WIDTH_MAX - WIDTH_PLOT) / 2; ++i)
            std::cout << ' ';
        for (int w = 0; w < WIDTH_PLOT; ++w)
            std::cout << (screen[HEIGHT_PLOT - h - 1][w] ? '#' : ' ');
        for (int i = 0; i < (WIDTH_MAX - WIDTH_PLOT) / 2; ++i)
            std::cout << ' ';
        std::cout << '|' << std::endl;
    }
    for (int i = 0; i < (HEIGHT_MAX - HEIGHT_PLOT) / 2; ++i)
    {
        std::cout << '|';
        for (int j = 0; j < WIDTH_MAX; ++j)
            std::cout << ' ';
        std::cout << '|' << std::endl;
    }
    std::cout << '+';
    for (int i = 0; i < WIDTH_MAX; ++i)
        std::cout << '-';
    std::cout << '+' << std::endl;
}