//
// Created by ivan on 30/10/2025.
//

#include "student_db3.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>

student_db3::student_db3(const std::string &db_path, size_t num_of_lines) {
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

            student* p_student = &students.back();

            email_students[p_student->m_email] = p_student;
        } catch (const std::exception& e) {
            std::cerr << "Skip: " << line << e.what() << std::endl;
        }
        num_of_lines--;
    }

    file.close();
}

std::vector<std::string> student_db3::get_all_emails() const {
    std::vector<std::string> emails;
    emails.reserve(students.size());

    for (const auto& student : students) {
        emails.push_back(student.m_email);
    }

    return emails;
}

std::vector<student> student_db3::get_top_100() const {
    // Some messed up way of sorting an array
    std::vector copy_students(students);

    std::vector<int> scores;

    for (const auto& student : copy_students) {
        double whole;
        std::modf(student.m_rating * 100, &whole);
        scores.push_back(static_cast<int>(whole));
    }

    std::ranges::sort(scores.begin(), scores.end());

    std::vector<student> result(100);

    for (const auto score : scores) {
        if (result.size() >= 100) {
            break;
        }
        int i = 0;
        while (i < copy_students.size()) {
            if (copy_students[i].m_rating == static_cast<float>(score) / 100.0f) {
                result.push_back(copy_students[i]);
                break;
            }
            ++i;
        }
        copy_students.erase(copy_students.begin() + i);
    }

    return result;
}

void student_db3::set_rating_by_email(const std::string &email, float new_rating) const {
    const auto email_iter = email_students.find(email);
    if (email_iter == email_students.end()) {
        return;
    }

    email_iter->second->m_rating = new_rating;
}

std::string student_db3::get_best_group() const {
    std::unordered_map<std::string, std::pair<float, int>> groups;

    for (const auto& student : students) {
        auto&[total_score, count] = groups[student.m_group];
        total_score += student.m_rating;
        count++;
    }

    std::vector<std::pair<std::string, std::pair<float, int>>> groups_data;

    std::ranges::transform(groups.begin(), groups.end(), std::back_inserter(groups_data),
                           [](const auto &kv) { return std::pair<std::string, std::pair<float, int>>(kv.first, kv.second); });

    std::ranges::sort(groups_data.begin(), groups_data.end(), [](const auto& s1, const auto& s2) {
        return s1.second.first / static_cast<float>(s1.second.second) > s2.second.first / static_cast<float>(s2.second.second);
    });

    return groups_data[0].first;
}
