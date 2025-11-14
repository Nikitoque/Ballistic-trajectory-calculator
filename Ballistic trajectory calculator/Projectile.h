#pragma once
#ifndef PROJECTILE_H
#define PROJECTILE_H
#include <utility>  
#include <vector>

class Projectile {
private:
    // --- INPUTS ---
    double initial_speed;     // v0 (м/с)
    double launch_angle_deg;  // alpha (градусы)
    double mass_kg;           // m (кг)
    double G = 9.81;    // Ускорение свободного падения

    // --- OUTPUTS (Расчетные результаты) ---
    // Здесь добавьте три поля, которые мы ищем:
    double max_height;
    double max_range;
    double total_time;

    double v0x;
    double v0y;

    std::vector<std::pair<double, double>> trajectory_points;

public:
    // 1. Конструктор для инициализации
    Projectile(double v0, double alpha_deg, double mass);

    // 2. Метод для выполнения всех расчётов
    void calculate_trajectory_data();

    // 3. Геттеры (для доступа к результатам)
    double getMaxHeight() const { return max_height; }
    double getRange() const { return max_range; }
    double getTotalTime() const { return total_time; }

    static double findInitialSpeed(double range_m, double angle_deg);

	static double findLaunchAngle(double range_m, double v0);

	static double findRangeAtTime(double v0, double angle_deg, double time_s);

    static double findHeightAtTime(double v0, double angle_deg, double time_s);

	static std::pair<double, double> findTimeForHeight(double v0, double angle_deg, double height_m);

    static std::pair<double, double> findAngleForRange(double v0, double range_m);

    // (Сеттеры для v0, alpha, mass мы добавим позже для гибкости)

    const std::vector<std::pair<double, double>>& getTrajectoryPoints() const { return trajectory_points; }
};

#endif // PROJECTILE_H