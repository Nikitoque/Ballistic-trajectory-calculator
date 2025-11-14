#include "Projectile.h"
#include <cmath> // Для константы M_PI

constexpr double M_PI = 3.14159265358979323846;

// Определение конструктора
Projectile::Projectile(double v0, double alpha_deg, double mass)
    : initial_speed(v0), launch_angle_deg(alpha_deg), mass_kg(mass)
{
    // 1. Конвертация угла для использования в тригонометрии
     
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

    // Очищаем предыдущие точки, если они были
    trajectory_points.clear();

    // Параметры для расчета траектории:
    const double TIME_STEP = 0.05; // Шаг времени (0.05 секунды)
    double currentTime = 0.0;

    while (currentTime <= total_time) {
        // Используем наши статические формулы для нахождения (x, y) в текущий момент времени.
        // Мы можем использовать findRangeAtTime и findHeightAtTime, но для эффективности 
        // лучше использовать прямые расчеты, основанные на v0x и v0y, которые мы уже рассчитали.

        double x = v0x * currentTime;
        double y = v0y * currentTime - 0.5 * G * std::pow(currentTime, 2);

        // Добавляем точку в вектор
        trajectory_points.push_back({ x, y });

        currentTime += TIME_STEP;
    }

    // Добавляем последнюю точку, если цикл не достиг точно total_time
    if (trajectory_points.back().first < max_range) {
        trajectory_points.push_back({ max_range, 0.0 });
    }
}

double Projectile::findInitialSpeed(double range_m, double angle_deg) {

    // Определяем константы, так как метод статический и не видит приватное поле G
    const double G = 9.81;
     

    // Конвертация угла в радианы
    double angle_rad = angle_deg * (M_PI / 180.0);

    // Проверка на деление на ноль (хорошая практика)
    if (std::sin(2.0 * angle_rad) <= 0) {
        // Если синус 0 или отрицателен (угол > 90), возвращаем 0 или выдаем ошибку
        return 0.0;
    }

    // v0 = sqrt(R * G / sin(2 * alpha))
    double v0 = std::sqrt((range_m * G) / std::sin(2.0 * angle_rad));

    return v0;
}

double Projectile::findLaunchAngle(double range_m, double v0) {
    
    const double G = 9.81;
     
    // Проверка на деление на ноль (хорошая практика)
    if (v0 <= 0) {
        // Если скорость 0 или отрицательна, возвращаем 0 или выдаем ошибку
        return 0.0;
    }
    // sin(2 * alpha) = (R * G) / (v0^2)
    double sin_2alpha = (range_m * G) / (v0 * v0);
    // Проверка диапазона синуса
    if (sin_2alpha < -1.0 || sin_2alpha > 1.0) {
        // Если значение вне диапазона [-1, 1], возвращаем 0 или выдаем ошибку
        return 0.0;
    }
    // 2 * alpha = arcsin((R * G) / (v0^2))
    double angle_rad = 0.5 * std::asin(sin_2alpha);
    // Конвертация обратно в градусы
    double angle_deg = angle_rad * (180.0 / M_PI);
    return angle_deg;
}

double Projectile::findHeightAtTime(double v0, double alpha_deg, double time_s) {
    const double G = 9.81;
     

    double alpha_rad = alpha_deg * (M_PI / 180.0);

    double v0y = v0 * std::sin(alpha_rad);

    double height = v0y * time_s - 0.5 * G * std::pow(time_s, 2);

    return height;
}

double Projectile::findRangeAtTime(double v0, double alpha_deg, double time_s) {
    double alpha_rad = alpha_deg * (M_PI / 180.0);

    // Горизонтальная составляющая начальной скорости
    double v0x = v0 * std::cos(alpha_rad);

    // x = v0x * t
    double range = v0x * time_s;

    return range;
}

std::pair<double, double> Projectile::findTimeForHeight(double v0, double alpha_deg, double height_m) {
    const double G = 9.81;
    double alpha_rad = alpha_deg * (M_PI / 180.0);
    double v0y = v0 * std::sin(alpha_rad);

    // Дискриминант: D = v0y^2 - 2 * G * h
    double discriminant = std::pow(v0y, 2) - 2.0 * G * height_m;

    if (discriminant < 0) {
        // Если D < 0, цель недостижима (запрошенная высота слишком велика)
        return { -1.0, -1.0 }; // Возвращаем отрицательное значение как признак ошибки
    }

    double sqrt_D = std::sqrt(discriminant);

    // Два решения для времени (подъем и спуск)
    double t1 = (v0y + sqrt_D) / G;
    double t2 = (v0y - sqrt_D) / G;

    // t1 всегда больше (если оба решения реальны), t2 меньше. 
    // Если t2 < 0, то цель достигается только на спуске, если t1 > 0.
    return { t1, t2 };
}

std::pair<double, double> Projectile::findAngleForRange(double v0, double range_m) {
    const double G = 9.81;

    // Аргумент для arcsin: sin_2a = (R * G) / v0^2
    double sin_2a_argument = (range_m * G) / std::pow(v0, 2);

    if (sin_2a_argument > 1.0) {
        // Если аргумент > 1, дальность R недостижима при данной v0
        return { -1.0, -1.0 }; // Возвращаем отрицательное значение как признак ошибки
    }

    // 2 * alpha = arcsin(sin_2a_argument)
    double two_alpha_rad = std::asin(sin_2a_argument);

    // Первое решение: alpha1 = (1/2) * (2 * alpha)
    double alpha1_rad = two_alpha_rad / 2.0;

    // Второе решение: sin(2a) = sin(180 - 2a). Второе решение угла 2a: (M_PI - 2*alpha_rad)
    double two_alpha_2_rad = M_PI - two_alpha_rad;
    double alpha2_rad = two_alpha_2_rad / 2.0;

    // Преобразование в градусы
    double alpha1_deg = alpha1_rad * (180.0 / M_PI);
    double alpha2_deg = alpha2_rad * (180.0 / M_PI);

    // Первое решение всегда меньше или равно 45 градусов.
    return { alpha1_deg, alpha2_deg };
}



