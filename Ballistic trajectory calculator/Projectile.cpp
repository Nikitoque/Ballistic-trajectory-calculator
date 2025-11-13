#include "Projectile.h"
#include <cmath> // Для константы M_PI

// Определение конструктора
Projectile::Projectile(double v0, double alpha_deg, double mass)
    : initial_speed(v0), launch_angle_deg(alpha_deg), mass_kg(mass)
{
    // 1. Конвертация угла для использования в тригонометрии
    // Используем M_PI из cmath
    constexpr double M_PI = 3.14159265358979323846;
    double alpha_rad = alpha_deg * (M_PI / 180.0);

    // 2. Расчет компонент скорости
    v0x = initial_speed * std::cos(alpha_rad);
    v0y = initial_speed * std::sin(alpha_rad);

}

void Projectile::calculate_trajectory_data() {

    // 1. Расчет Общего времени полета (T)
    total_time = (2.0 * v0y) / G;

    // 2. Расчет Максимальной высоты (H_max)
    // Используем формулу: v0y^2 / (2*G)
    // pow(x, 2) возводит число x в степень 2
    max_height = (std::pow(v0y, 2)) / (2.0 * G);

    // 3. Расчет Дальности полета (R)
    // R = v0x * T
    max_range = v0x * total_time;

    // (В будущем здесь будет код для расчета точек траектории)
}
