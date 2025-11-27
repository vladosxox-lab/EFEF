#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>

int main() {
    setlocale(LC_ALL, "RU");
    double pi = 0.0;
    long long n = 0;
    int sign = 1;

    auto start_time = std::chrono::steady_clock::now();
    auto target_duration = std::chrono::seconds(15);

    std::cout << "Вычисление числа ПИ по ряду Лейбница..." << std::endl;
    std::cout << "Программа будет выполняться  15 секунд" << std::endl;

    while (true) {
        // Формула Лейбница: π/4 = 1 - 1/3 + 1/5 - 1/7 + 1/9 - ...
        double term = 1.0 / (2 * n + 1);
        pi += sign * term;
        sign = -sign;
        n++;

        // Проверяем, прошло ли 15 секунд
        auto current_time = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - start_time);

        if (elapsed >= target_duration) {
            break;
        }

        // Небольшая пауза для снижения нагрузки на процессор
        if (n % 1000000 == 0) {
            std::this_thread::sleep_for(std::chrono::microseconds(100));
        }
    }

    // Умножаем на 4, так как ряд дает π/4
    pi *= 4;

    auto end_time = std::chrono::steady_clock::now();
    auto total_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end_time - start_time);

    std::cout << std::fixed << std::setprecision(15);
    std::cout << "\nРезультат:" << std::endl;
    std::cout << "Вычисленное значение π: " << pi << std::endl;
    std::cout << "Количество просуммированных членов ряда: " << n << std::endl;
    std::cout << "Время выполнения: " << total_duration.count() / 1000.0 << " секунд" << std::endl;
    std::cout << "Скорость: " << n / (total_duration.count() / 1000.0) << " итераций/сек" << std::endl;

    return 0;
}