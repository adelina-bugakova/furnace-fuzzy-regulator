#include "ssd1306.h"
#include "fonts.h"
#include "furnace.h"
#include "solver.h"
#include "fuzzy_regulator.h"
#include "printer.h"
#include "app.h"

#include <vector>
#include <array>
#include <algorithm>

float u = 150;

void App_Main(void)
{
    SSD1306_Init();
    SSD1306_Fill(SSD1306_COLOR_BLACK);
    SSD1306_UpdateScreen();

    Furnace_params p;
    p.T_0 = 2; p.k_0 = 5; p.T_m = 0.01; p.k_m = 20;
    p.T_d = 0.05; p.k_d = 0.10;
    p.theta_dot_min = -5; p.theta_dot_max = 10;
    p.u_e_max = 12; p.mu_dot_max = 30;
    p.mu_min = 0; p.mu_max = 100; p.u_m_max = 1;

    std::array<std::pair<float, float>, 4> limits;
    limits[0] = {-1e6, 1e6};
    limits[1] = {-p.u_e_max, p.u_e_max};
    limits[2] = {p.mu_min, p.mu_max};
    limits[3] = {-p.mu_dot_max, p.mu_dot_max};

    Terms terms_err, terms_spd, terms_out;
    terms_err.n = 5;
    terms_err.a = { -400, -400, -70, -20, 130 };
    terms_err.b = { -400, -70, -15, 40, 400 };
    terms_err.c = { -150, -20, 30, 400, 400 };

    terms_spd.n = 5;
    terms_spd.a = { -15, -15, -8, 0, 8 };
    terms_spd.b = { -15, -8, 0, 8, 15 };
    terms_spd.c = { -8, 0, 8, 15, 15 };

    terms_out.n = 5;
    terms_out.min_val = -1.0f; terms_out.max_val = 1.0f;
    terms_out.a = { -1.1, -1.0, -0.7, 0.0, 0.8 };
    terms_out.b = { -1.0, -0.8, -0.6, 0.6, 1.0 };
    terms_out.c = { -0.9, -0.7, 0.8, 1.0, 1.1 };

    std::vector<std::vector<int>> rules = {
        {0, 0, 1, 1, 2},
		{0, 1, 2, 3, 3},
		{1, 2, 2, 3, 4},
        {2, 3, 3, 4, 4},
		{4, 4, 4, 4, 4}
    };

    auto reg = [&terms_err, &terms_spd, &rules, &terms_out](float err, float spd) {
        return fuzzy_regulator(err, spd, terms_err, terms_spd, rules, terms_out);
    };

    std::array<float, 4> x_cur = {0.0f, 0.0f, 0.0f, 0.0f};
    std::vector<float> vec_x_cur(4), k1(4), k2(4), k3(4), k4(4), x2(4), x3(4), x4(4);

    float h = 0.01f;
    float dx0_cur = 0.0f;
    float t_cur = 0.0f;

    Plot plt;
    uint32_t last_updated = 0;
    uint32_t last_display_update = 0;

    while (1)
    {
        if (HAL_GetTick() - last_updated >= 10)
        {
            last_updated = HAL_GetTick();

            int steps_per_tick = 10;

            for (int step = 0; step < steps_per_tick; ++step)
            {
				t_cur += h;

				float u_ctrl = reg(u - x_cur[0], dx0_cur);

				for(int i=0; i<4; ++i) vec_x_cur[i] = x_cur[i];

				k1 = ODE_furnace(t_cur, u_ctrl, vec_x_cur, p);

				float t2 = t_cur + h / 2.0f;
				for (int j = 0; j < 4; ++j) x2[j] = x_cur[j] + (h / 2.0f) * k1[j];
				k2 = ODE_furnace(t2, u_ctrl, x2, p);

				for (int j = 0; j < 4; ++j) x3[j] = x_cur[j] + (h / 2.0f) * k2[j];
				k3 = ODE_furnace(t2, u_ctrl, x3, p);

				float t4 = t_cur + h;
				for (int j = 0; j < 4; ++j) x4[j] = x_cur[j] + h * k3[j];
				k4 = ODE_furnace(t4, u_ctrl, x4, p);

				for (int j = 0; j < 4; ++j)
				{
					float x_next = x_cur[j] + (h / 6.0f) * (k1[j] + 2.0f * k2[j] + 2.0f * k3[j] + k4[j]);
					x_next = std::max(x_next, limits[j].first);
					x_next = std::min(x_next, limits[j].second);
					if (j == 0) dx0_cur = (x_next - x_cur[j]) / h;
					x_cur[j] = x_next;
				}

				plt.add_x(x_cur[0], t_cur);
            }
        }

        if (HAL_GetTick() - last_display_update >= 200)
        {
            last_display_update = HAL_GetTick();
            print_to_oled(plt, u, x_cur[0], t_cur);
        }
    }
}
