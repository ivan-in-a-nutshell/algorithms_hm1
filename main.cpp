#include <chrono>
#include <filesystem>
#include <iostream>
#include <random>

#include "include/student_db1.hpp"
#include "include/student_db2.hpp"
#include "include/student_db3.hpp"

void test_db1(const std::string& file_path, const std::vector<int>& num_of_lines_array) {
    for (const size_t num_of_lines : num_of_lines_array) {
        std::cout << "-----------------------------------------------------------" << std::endl;
        std::cout << "Завантаження бази першого типу даних в пам'ять..." << std::endl;
        auto start_load = std::chrono::high_resolution_clock::now();

        student_db1 db(file_path, num_of_lines);

        auto end_load = std::chrono::high_resolution_clock::now();
        auto load_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_load - start_load).count();
        std::cout << "Базу завантажено за " << load_duration << " мс. ("
                  << num_of_lines << " студентів)\n" << std::endl;

        std::vector<std::string> emails = db.get_all_emails();
        std::cout << "Запуск 10-секундного тесту продуктивності..." << std::endl;

        std::random_device rd;
        std::mt19937 rng(rd());
        std::discrete_distribution op_dist({1, 10, 100});
        std::uniform_int_distribution<> email_idx_dist(0, emails.size() - 1);
        std::uniform_real_distribution<float> rating_dist(0.0, 100.0);

        long long operations_count = 0;
        auto start_sim = std::chrono::high_resolution_clock::now();
        auto end_sim = start_sim;

        while (std::chrono::duration_cast<std::chrono::seconds>(end_sim - start_sim).count() < 10)
        {
            switch (op_dist(rng) + 1) {
                case 1: {
                    auto top100 = db.get_top_100();
                    break;
                }
                case 2: {
                    const std::string& email = emails[email_idx_dist(rng)];
                    float new_rating = rating_dist(rng);
                    db.set_rating_by_email(email, new_rating);
                    break;
                }
                case 3: {
                    std::string best_group = db.get_best_group();
                    break;
                }
                default: continue;
            }

            operations_count++;
            end_sim = std::chrono::high_resolution_clock::now();
        }

        auto sim_duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_sim - start_sim).count();
        double sim_duration_s = sim_duration_ms / 1000.0;

        std::cout << "\n--- Результати симуляції ---" << std::endl;
        std::cout << "Виконано " << operations_count << " операцій за "
                  << sim_duration_ms << " мс." << std::endl;
    }
}

void test_db2(const std::string& file_path, const std::vector<int>& num_of_lines_array) {
    for (const size_t num_of_lines : num_of_lines_array) {
        std::cout << "-----------------------------------------------------------" << std::endl;
        std::cout << "Завантаження бази другого типу даних в пам'ять..." << std::endl;
        auto start_load = std::chrono::high_resolution_clock::now();

        student_db2 db(file_path, num_of_lines);

        auto end_load = std::chrono::high_resolution_clock::now();
        auto load_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_load - start_load).count();
        std::cout << "Базу завантажено за " << load_duration << " мс. ("
                  << num_of_lines << " студентів)\n" << std::endl;

        std::vector<std::string> emails = db.get_all_emails();
        std::cout << "Запуск 10-секундного тесту продуктивності..." << std::endl;

        std::random_device rd;
        std::mt19937 rng(rd());
        std::discrete_distribution op_dist({1, 10, 100});
        std::uniform_int_distribution<> email_idx_dist(0, emails.size() - 1);
        std::uniform_real_distribution<float> rating_dist(0.0, 100.0);

        long long operations_count = 0;
        auto start_sim = std::chrono::high_resolution_clock::now();
        auto end_sim = start_sim;

        while (std::chrono::duration_cast<std::chrono::seconds>(end_sim - start_sim).count() < 10)
        {
            switch (op_dist(rng) + 1) {
                case 1: {
                    auto top100 = db.get_top_100();
                    break;
                }
                case 2: {
                    const std::string& email = emails[email_idx_dist(rng)];
                    float new_rating = rating_dist(rng);
                    db.set_rating_by_email(email, new_rating);
                    break;
                }
                case 3: {
                    std::string best_group = db.get_best_group();
                    break;
                }
                default: continue;
            }

            operations_count++;
            end_sim = std::chrono::high_resolution_clock::now();
        }

        auto sim_duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_sim - start_sim).count();
        double sim_duration_s = sim_duration_ms / 1000.0;

        std::cout << "\n--- Результати симуляції ---" << std::endl;
        std::cout << "Виконано " << operations_count << " операцій за "
                  << sim_duration_ms << " мс." << std::endl;
    }
}

void test_db3(const std::string& file_path, const std::vector<int>& num_of_lines_array) {
    for (const size_t num_of_lines : num_of_lines_array) {
        std::cout << "-----------------------------------------------------------" << std::endl;
        std::cout << "Завантаження бази третього типу даних в пам'ять..." << std::endl;
        auto start_load = std::chrono::high_resolution_clock::now();

        student_db3 db(file_path, num_of_lines);

        auto end_load = std::chrono::high_resolution_clock::now();
        auto load_duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_load - start_load).count();
        std::cout << "Базу завантажено за " << load_duration << " мс. ("
                  << num_of_lines << " студентів)\n" << std::endl;

        std::vector<std::string> emails = db.get_all_emails();
        std::cout << "Запуск 10-секундного тесту продуктивності..." << std::endl;

        std::random_device rd;
        std::mt19937 rng(rd());
        std::discrete_distribution op_dist({1, 10, 100});
        std::uniform_int_distribution<> email_idx_dist(0, emails.size() - 1);
        std::uniform_real_distribution<float> rating_dist(0.0, 100.0);

        long long operations_count = 0;
        auto start_sim = std::chrono::high_resolution_clock::now();
        auto end_sim = start_sim;

        while (std::chrono::duration_cast<std::chrono::seconds>(end_sim - start_sim).count() < 10)
        {
            switch (op_dist(rng) + 1) {
                case 1: {
                    auto top100 = db.get_top_100();
                    break;
                }
                case 2: {
                    const std::string& email = emails[email_idx_dist(rng)];
                    float new_rating = rating_dist(rng);
                    db.set_rating_by_email(email, new_rating);
                    break;
                }
                case 3: {
                    std::string best_group = db.get_best_group();
                    break;
                }
                default: continue;
            }

            operations_count++;
            end_sim = std::chrono::high_resolution_clock::now();
        }

        auto sim_duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_sim - start_sim).count();
        double sim_duration_s = sim_duration_ms / 1000.0;

        std::cout << "\n--- Результати симуляції ---" << std::endl;
        std::cout << "Виконано " << operations_count << " операцій за "
                  << sim_duration_ms << " мс." << std::endl;
    }
}

void test_sorting(const std::string& file_path) {

    student_db1 db(file_path, 100000);

    std::cout << "Test sorting" << std::endl;

    std::cout << "-------------" << std::endl;

    std::cout << "Test custom sorting" << std::endl;
    auto start = std::chrono::high_resolution_clock::now();
    auto a = db.tree_traverse_sort();
    auto end = std::chrono::high_resolution_clock::now();
    auto time = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    std::cout << time << " microseconds" << std::endl;

    std::cout << "Test built in sorting" << std::endl;
    start = std::chrono::high_resolution_clock::now();
    auto b = db.standart_sort();
    end = std::chrono::high_resolution_clock::now();
    time = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
    std::cout << time << " microseconds" << std::endl;
}

int main() {
    const std::string file_path{"../students.csv"};

    const std::vector lines{100, 1000, 10000, 100000};

    test_db1(file_path, lines);
    std::cout << std::endl << "--------------------------------------------------------------------------------------" << std::endl;
    test_db2(file_path, lines);
    std::cout << std::endl << "--------------------------------------------------------------------------------------" << std::endl;
    test_db3(file_path, lines);
    std::cout << std::endl << "--------------------------------------------------------------------------------------" << std::endl;
    test_sorting(file_path);

    return 0;
}
