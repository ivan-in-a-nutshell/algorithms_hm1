//
// Created by ivan on 30/10/2025.
//

#ifndef HW1_STUDENT_DB_3_HPP
#define HW1_STUDENT_DB_3_HPP
#include <unordered_map>
#include <vector>

#include "student.hpp"


class student_db3 {
    std::vector<student> students;

    std::unordered_map<std::string, student*> email_students;

public:
    explicit student_db3(const std::string& db_path, size_t num_of_lines);
    [[nodiscard]] std::vector<std::string> get_all_emails() const;

    [[nodiscard]] std::vector<student> get_top_100() const;
    void set_rating_by_email(const std::string& email, float new_rating) const;
    [[nodiscard]] std::string get_best_group() const;
};


#endif //HW1_STUDENT_DB_3_HPP