#pragma once
#ifndef PROJECTILE_H
#define PROJECTILE_H

class Projectile {
private:
    // --- INPUTS ---
    double initial_speed;     // v0 (м/с)
    double launch_angle_deg;  // alpha (градусы)
    double mass_kg;           // m (кг)
    const double G = 9.81;    // Ускорение свободного падения

    // --- OUTPUTS (Расчетные результаты) ---
    // Здесь добавьте три поля, которые мы ищем:
    double max_height;
    double max_range;
    double total_time;

    double v0x;
    double v0y;

public:
    // 1. Конструктор для инициализации
    Projectile(double v0, double alpha_deg, double mass);

    // 2. Метод для выполнения всех расчётов
    void calculate_trajectory_data();

    // 3. Геттеры (для доступа к результатам)
    double getMaxHeight() const { return max_height; }
    double getRange() const { return max_range; }
    double getTotalTime() const { return total_time; }

    // (Сеттеры для v0, alpha, mass мы добавим позже для гибкости)
};

#endif // PROJECTILE_H