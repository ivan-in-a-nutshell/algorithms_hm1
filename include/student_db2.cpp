//
// Created by ivan on 30/10/2025.
//

#include "student_db2.hpp"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <unordered_map>

student_db2::student_db2(const std::string &db_path, size_t num_of_lines) {
    std::ifstream file{db_path};
    if (!file.is_open()) {
        std::cerr << "Failed to open file " << db_path << std::endl;
        return;
    }

    std::string line;

    std::getline(file, line);

    students.reserve(num_of_lines);

    while (std::getline(file, line) && num_of_lines > 0) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);

        try {
            student s;
            std::string field;

            std::getline(ss, s.m_name, ',');
            std::getline(ss, s.m_surname, ',');
            std::getline(ss, s.m_email, ',');

            std::getline(ss, field, ',');
            s.m_birth_year = std::stoi(field);

            std::getline(ss, field, ',');
            s.m_birth_month = std::stoi(field);

            std::getline(ss, field, ',');
            s.m_birth_day = std::stoi(field);

            std::getline(ss, s.m_group, ',');

            std::getline(ss, field, ',');
            s.m_rating = std::stof(field);

            std::string phone_number;
            std::getline(ss, phone_number);
            if (phone_number.back() == '\r') {
                phone_number.pop_back();
            }
            s.m_phone_number = phone_number;

            students.push_back(s);
        } catch (const std::exception& e) {
            std::cerr << "Skip: " << line << e.what() << std::endl;
        }
        num_of_lines--;
    }

    file.close();
}

std::vector<std::string> student_db2::get_all_emails() const {
    std::vector<std::string> emails;
    emails.reserve(students.size());

    for (const auto& student : students) {
        emails.push_back(student.m_email);
    }

    return emails;
}

std::vector<student> student_db2::get_top_100() const {
    std::vector sorted_students{students};

    std::ranges::sort(sorted_students, [](const student& s1, const student& s2) {
            return s1.m_rating > s2.m_rating;
        });

    std::vector<student> result(100);
    for (int i = 0; i < 100; i++) {
        result.push_back(sorted_students.at(i));
    }

    return result;
}

void student_db2::set_rating_by_email(const std::string &email, float new_rating) const {
    for (auto student : students) {
        if (student.m_email == email) {
            student.m_rating = new_rating;
            return;
        }
    }
}

std::string student_db2::get_best_group() const {
    std::unordered_map<std::string, std::pair<float, int>> groups;

    for (const auto& student : students) {
        auto&[total_score, count] = groups[student.m_group];
        total_score += student.m_rating;
        count++;
    }

    std::string best_group;
    float best_score = 0;

    for (auto &[group, stats] : groups) {
        if (const float curr_score = stats.first / static_cast<float>(stats.second); curr_score > best_score) {
            best_score = curr_score;
            best_group = group;
        }
    }

    return best_group;
}

