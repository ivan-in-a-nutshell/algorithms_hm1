//
// Created by ivan on 24/10/2025.
//

#ifndef HW1_STUDENT_DB_HPP
#define HW1_STUDENT_DB_HPP
#include <vector>
#include <map>
#include <set>
#include <unordered_map>

#include "student.hpp"

struct GroupData {
    float total_rating = 0;
    int student_count = 0;
};

class student_db1 {
    std::vector<student> students;

    struct CompareByRatingPtr {
        bool operator()(const student* a, const student* b) const {
            return std::tie(a->m_rating, a) < std::tie(b->m_rating, b);
        }
    };

    using RatingSet = std::set<student*, CompareByRatingPtr>;


    RatingSet student_rating_set;
    std::unordered_map<std::string, RatingSet::iterator> student_email_rating_map;
    std::unordered_map<std::string, GroupData> student_group_stat_map;

public:
    explicit student_db1(const std::string& db_path, size_t num_of_lines);
    std::vector<std::string> get_all_emails() const;

    std::vector<student> get_top_100() const;
    void set_rating_by_email(const std::string& email, float new_rating);
    std::string get_best_group();

    std::vector<const student*> tree_traverse_sort() const;
    std::vector<const student*> standart_sort() const;
    static void write_to_csv(const std::string& file, const std::vector<student*>& sorted_students) ;
};



#endif //HW1_STUDENT_DB_HPP