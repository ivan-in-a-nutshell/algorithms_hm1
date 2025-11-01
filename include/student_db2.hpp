//
// Created by ivan on 30/10/2025.
//

#ifndef HW1_STUDENT_DB_2_HPP
#define HW1_STUDENT_DB_2_HPP
#include <vector>

#include "student.hpp"


class student_db2 {
    std::vector<student> students;

public:
    explicit student_db2(const std::string& db_path, size_t num_of_lines);
    [[nodiscard]] std::vector<std::string> get_all_emails() const;

    [[nodiscard]] std::vector<student> get_top_100() const;
    void set_rating_by_email(const std::string& email, float new_rating) const;
    [[nodiscard]] std::string get_best_group() const;
};


#endif //HW1_STUDENT_DB_2_HPP