//
// Created by ivan on 24/10/2025.
//

#include "student_db1.hpp"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <ranges>
#include <sstream>

student_db1::student_db1(const std::string &db_path, size_t num_of_lines) {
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

            student* student_ptr = &students.back();

            auto&[total_rating, student_count] = student_group_stat_map[student_ptr->m_group];
            total_rating += student_ptr->m_rating;
            student_count++;

            auto [set_iterator, _] = student_rating_set.insert(student_ptr);

            student_email_rating_map[student_ptr->m_email] = set_iterator;
        } catch (const std::exception& e) {
            std::cerr << "Skip: " << line << e.what() << std::endl;
        }
        num_of_lines--;
    }

    file.close();
}

std::vector<std::string> student_db1::get_all_emails() const {
    std::vector<std::string> emails;
    emails.reserve(students.size());

    for (const auto& student : students) {
        emails.push_back(student.m_email);
    }

    return emails;
}

std::vector<student> student_db1::get_top_100() const {
    std::vector<student> result;
    result.reserve(100);

    for (auto it = student_rating_set.rbegin(); it != student_rating_set.rend() && result.size() < 100; ++it) {
        result.push_back(**it);
    }

    return result;
}

void student_db1::set_rating_by_email(const std::string& email, float new_rating) {
    auto map_iterator = student_email_rating_map.find(email);
    if (map_iterator == student_email_rating_map.end()) {
        return;
    }

    auto set_iterator = map_iterator->second;
    student* p_student = *set_iterator;
    float old_rating = p_student->m_rating;

    if (old_rating == new_rating) {
        return;
    }

    auto& [total_rating, student_count] = student_group_stat_map.at(p_student->m_group);
    total_rating = total_rating - old_rating + new_rating;

    student_rating_set.erase(set_iterator);
    p_student->m_rating = new_rating;
    auto [new_set_iterator, _] = student_rating_set.insert(p_student);

    map_iterator->second = new_set_iterator;
}

std::string student_db1::get_best_group() {
    std::string best_group;
    float max_avg = -1;

    for (const auto& [group_name, stats] : student_group_stat_map) {
        if (stats.student_count == 0) {
            continue;
        }

        if (const float avg = stats.total_rating / stats.student_count; avg > max_avg) {
            max_avg = avg;
            best_group = group_name;
        }
    }

    return best_group;
}

std::vector<const student*> student_db1::tree_traverse_sort() const {
    std::vector<const student*> sorted_students;
    sorted_students.reserve(student_rating_set.size());

    std::copy(student_rating_set.rbegin(), student_rating_set.rend(), std::back_inserter(sorted_students));

    return sorted_students;
}

std::vector<const student *> student_db1::standart_sort() const {
    std::vector<const student*> sorted_students;
    sorted_students.reserve(students.size());

    std::ranges::transform(students.begin(), students.end(),std::back_inserter(sorted_students),
        [](const student& s) {
            return &s;
        } );

    std::ranges::sort(sorted_students,
        [](const student* s1, const student* s2) {
            return std::tie(s1->m_rating, s1) > std::tie(s2->m_rating, s2);
        });

    return sorted_students;
}


void student_db1::write_to_csv(const std::string& file, const std::vector<student*>& sorted_students) {
    std::ofstream ofs(file);
    if (!ofs.is_open()) {
        std::cerr << "Failed to open file " << file << std::endl;
    }
    ofs << "name,surname,email,birth_year,birth_month,birth_day,group,rating,phone_number\n";

    for (const auto p_student : sorted_students) {
        ofs << p_student->m_name << ","
             << p_student->m_surname << ","
             << p_student->m_email << ","
             << p_student->m_birth_year << ","
             << p_student->m_birth_month << ","
             << p_student->m_birth_day << ","
             << p_student->m_group << ","
             << std::fixed << std::setprecision(2) << p_student->m_rating << ","
             << p_student->m_phone_number << "\n";
    }

    ofs.close();
}
