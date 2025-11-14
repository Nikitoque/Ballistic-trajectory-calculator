#include <iostream>
#include <iomanip> // Для форматирования вывода
#include "Projectile.h"

int main()
{
    setlocale(LC_ALL, "Russian");

	std::cout << "--- Калькулятор баллистической траектории ---" << std::endl;
	std::cout << " 1. Прямой расчет (Дальность, максимальная высота, время)\n 2.Найти v0 (По дальности и углу)\n 3. Найти угол (По дальности и скорости)\n 4. Найти высоту или дальность (По времени)\n 5. Найти время (По высоте)\n" << std::endl;
    
	int slover_choice;
	std::cin >> slover_choice;

	switch (slover_choice) {
		case 1: {
			double v0, angle_deg, mass;
			std::cout << "Введите начальную скорость (м/с): ";
			std::cin >> v0;
			std::cout << "Введите угол запуска (градусы): ";
			std::cin >> angle_deg;
			std::cout << "Введите массу снаряда (кг): ";
			std::cin >> mass;
			Projectile projectile(v0, angle_deg, mass);
			projectile.calculate_trajectory_data();
			std::cout << std::fixed << std::setprecision(2);
			std::cout << "Максимальная высота: " << projectile.getMaxHeight() << " м\n";
			std::cout << "Дальность полета: " << projectile.getRange() << " м\n";
			std::cout << "Общее время полета: " << projectile.getTotalTime() << " с\n";

			std::cout << "\n--- Координаты траектории (X, Y) ---\n";
			std::cout << "X (m), Y (m)\n"; // Заголовок CSV

			for (const auto& point : projectile.getTrajectoryPoints()) {
				// Формат CSV: X,Y
				std::cout << point.first << "," << point.second << "\n";
			}

			std::cout << "------------------------------------------\n";
			std::cout << "Скопируйте данные выше в Excel или онлайн-плоттер для просмотра графика.\n";

			break;
		}
		case 2: {
			double range_m, angle_deg;
			std::cout << "Введите дальность полета (м): ";
			std::cin >> range_m;
			std::cout << "Введите угол запуска (градусы): ";
			std::cin >> angle_deg;
			double v0 = Projectile::findInitialSpeed(range_m, angle_deg);
			std::cout << "Необходимая начальная скорость: " << v0 << " м/с\n";
			break;
		}

		case 3: {
			double range_m, v0;
			std::cout << "Введите дальность полета (м): ";
			std::cin >> range_m;
			std::cout << "Введите начальную скорость (м/с): ";
			std::cin >> v0;
			double angle_deg = Projectile::findLaunchAngle(range_m, v0);
			std::cout << "Необходимый угол запуска: " << angle_deg << " градусы\n";
			break;
		}

		case 4: {
			double v0, angle_deg, time_s;
			std::cout << "Введите начальную скорость (м/с): ";
			std::cin >> v0;
			std::cout << "Введите угол запуска (градусы): ";
			std::cin >> angle_deg;
			std::cout << "Введите время (с): ";
			std::cin >> time_s;
			double height = Projectile::findHeightAtTime(v0, angle_deg, time_s);
			double range = Projectile::findRangeAtTime(v0, angle_deg, time_s);
			std::cout << "Высота в этот момент: " << height << " м\n";
			std::cout << "Дальность в этот момент: " << range << " м\n";
			break;
		}

		case 5: {
			double v0, angle_deg, height_m;
			std::cout << "Введите начальную скорость (м/с): ";
			std::cin >> v0;
			std::cout << "Введите угол запуска (градусы): ";
			std::cin >> angle_deg;
			std::cout << "Введите высоту (м): ";
			std::cin >> height_m;
			auto times = Projectile::findTimeForHeight(v0, angle_deg, height_m);
			if (times.first < 0 && times.second < 0) {
				std::cout << "Запрошенная высота недостижима с заданными параметрами.\n";
			} else {
				std::cout << "Время подъема до высоты: " << times.second << " с\n";
				std::cout << "Время спуска с высоты: " << times.first << " с\n";
			}
			break;
		}
		
		default:
			std::cout << "Некорректный выбор. Пожалуйста, перезапустите программу и выберите правильный вариант.\n";
			break;
	}



    

    return 0;
}
