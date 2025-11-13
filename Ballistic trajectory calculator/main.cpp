// Ballistic trajectory calculator.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <iomanip> // Для форматирования вывода
#include "Projectile.h"

int main()
{
    setlocale(LC_ALL, "Russian");

    // Инициализация снаряда: v0=50 м/с, угол=45°, масса=10 кг
    Projectile ball(50.0, 45.0, 10.0);

    // Выполнение расчетов
    ball.calculate_trajectory_data();

    // Настройка вывода для двух знаков после запятой
    std::cout << std::fixed << std::setprecision(2);

    // Вывод результатов с использованием Геттеров
    std::cout << "\n--- Результаты баллистического расчета ---" << std::endl;
    std::cout << "Начальная скорость: 50.00 м/с, Угол: 45.00 °" << std::endl;
    std::cout << "------------------------------------------" << std::endl;

    std::cout << "Максимальная высота (H_max): "
        << ball.getMaxHeight() << " м" << std::endl;

    std::cout << "Дальность полета (R):       "
        << ball.getRange() << " м" << std::endl;

    std::cout << "Общее время полета (T):     "
        << ball.getTotalTime() << " с" << std::endl;

    return 0;
}
