//
// Created by ivan on 24/10/2025.
//

#include "student.hpp"

student::student(const std::string &m_name, const std::string &m_surname, const std::string &m_email,
    const int m_birth_year, const int m_birth_month, const int m_birth_day,
    const std::string &m_group, const float m_rating, const std::string &m_phone_number) {
    this->m_name = m_name;
    this->m_surname = m_surname;
    this->m_email = m_email;
    this->m_birth_year = m_birth_year;
    this->m_birth_month = m_birth_month;
    this->m_birth_day = m_birth_day;
    this->m_group = m_group;
    this->m_rating = m_rating;
    this->m_phone_number = m_phone_number;
}

student::student() {
    this->m_birth_day = 0;
    this->m_birth_month = 0;
    this->m_birth_year = 0;
    this->m_rating = 0;
}
