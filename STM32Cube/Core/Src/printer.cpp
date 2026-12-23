#define HEIGHT_MAX 64
#define WIDTH_MAX 128
#define HEIGHT_PLOT 50
#define WIDTH_PLOT 100
#define MAX_TEMP 500
#define MAX_TIME 200
#define HPX (MAX_TEMP / HEIGHT_PLOT)
#define WPX 2.0f

#include "printer.h"
#include "ssd1306.h"
#include <cmath>
#include <cstdio>
#include <algorithm>

Plot::Plot()
{
    data = std::vector<float>(WIDTH_PLOT, 0.0f);
    n_cur = 0;
    last_updated = -WPX;
}

bool Plot::add_x(float x, float t)
{
    if (t - this->last_updated >= WPX)
    {
        if (this->n_cur < WIDTH_PLOT)
        {
            this->data[n_cur] = x;
        }
        else
        {
            // Сдвиг массива влево
            for (int i = 0; i < WIDTH_PLOT - 1; ++i)
                this->data[i] = this->data[i + 1];
            this->data[WIDTH_PLOT - 1] = x;
        }
        ++this->n_cur;
        this->last_updated = t;
        return true;
    }
    return false;
}

void print_to_oled(const Plot& plot, float cmd, float cur, float tim)
{
    SSD1306_Fill(SSD1306_COLOR_BLACK);

    int x_start = 5;
    int y_start = (HEIGHT_MAX - HEIGHT_PLOT) / 2;     // 7
    int x_end = x_start + WIDTH_PLOT - 1;             // 104
    int y_end = y_start + HEIGHT_PLOT - 1;            // 56


    int limit = std::min(plot.n_cur, WIDTH_PLOT);

    if (limit > 1)
    {
        // Рисуем линии между соседними точками
        for (int w = 0; w < limit - 1; ++w)
        {
            // Текущая точка
            int h1 = std::round(plot.data[w] / HPX);
            h1 = std::min(HEIGHT_PLOT - 1, std::max(0, h1));
            int x1 = x_start + w;
            int y1 = y_start + (HEIGHT_PLOT - 1 - h1);

            // Следующая точка
            int h2 = std::round(plot.data[w+1] / HPX);
            h2 = std::min(HEIGHT_PLOT - 1, std::max(0, h2));
            int x2 = x_start + w + 1;
            int y2 = y_start + (HEIGHT_PLOT - 1 - h2);

            SSD1306_DrawLine(x1, y1, x2, y2, SSD1306_COLOR_WHITE);
        }
    }
    else if (limit == 1)
    {
        // Если точка пока всего одна, рисуем её пикселем
        int h1 = std::round(plot.data[0] / HPX);
        h1 = std::min(HEIGHT_PLOT - 1, std::max(0, h1));
        SSD1306_DrawPixel(x_start, y_start + (HEIGHT_PLOT - 1 - h1), SSD1306_COLOR_WHITE);
    }

    char str1[3], str2[3], str3[3];
	std::sprintf (str1, "%d", (int)std::round(cmd));
	std::sprintf (str2, "%d", (int)std::round(cur));
	std::sprintf (str3, "%d", (int)std::round(tim)); // Время
	SSD1306_GotoXY (x_end + 1, 0);
	SSD1306_Puts ("CMD", &Font_7x10, SSD1306_COLOR_WHITE);
	SSD1306_GotoXY (x_end + 1, 10);
	SSD1306_Puts (str1, &Font_7x10, SSD1306_COLOR_WHITE);
	SSD1306_GotoXY (x_end + 1, 22);
	SSD1306_Puts ("CUR", &Font_7x10, SSD1306_COLOR_WHITE);
	SSD1306_GotoXY (x_end + 1, 32);
	SSD1306_Puts (str2, &Font_7x10, SSD1306_COLOR_WHITE);
	SSD1306_GotoXY (x_end + 1, 43);
	SSD1306_Puts ("TIM", &Font_7x10, SSD1306_COLOR_WHITE);
	SSD1306_GotoXY (x_end + 1, 53);
	SSD1306_Puts (str3, &Font_7x10, SSD1306_COLOR_WHITE);

    SSD1306_UpdateScreen();
}
