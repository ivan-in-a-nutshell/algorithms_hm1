//
// Created by ivan on 24/10/2025.
//

#ifndef HW1_STUDENT_HPP
#define HW1_STUDENT_HPP
#include <string>


class student {
public:
    std::string m_name;     // ім'я українською
    std::string m_surname;      // прізвище українською
    std::string m_email;     // [a-z.]*@student.org
    int m_birth_year;     // 1950..2010
    int m_birth_month;     // 1..12
    int m_birth_day;     // 1..Number of days in m_birth_month
    std::string m_group;        // [A-Z][A-Z][A-Z]-[0-9][0-9]
    float m_rating;     // 0..100
    std::string m_phone_number; // 38(0xx)xx-xx-xxx

    student();
    student(const std::string& m_name, const std::string& m_surname, const std::string& m_email,
        int m_birth_year, int m_birth_month, int m_birth_day,
        const std::string& m_group, float m_rating, const std::string& m_phone_number);
};

#endif //HW1_STUDENT_HPP