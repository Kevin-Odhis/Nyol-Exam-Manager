#pragma once
#include <string>
#include <vector>
struct Subject
{
    std::string subject{""};
    int marks{-1};
    std::string level{""};
    std::string exam_name="";
    // level method
    std::string get_level(const std::string &category) const;
};
struct Studentmerit
{
    std::string name{""};
    std::string upi{""};
    int t_marks{0};
    std::string sex{"Unspecified"};
    int rank{-1};
    int t_points{0};
    std::vector<Subject> subjects;
    std::vector<Subject> combined_subjects={};

        // computation methods
    std::pair<std::string, std::string> average_level(const std::string &category) const;
    int total_marks(const std::string &category) const;
    int total_points(const std::string &category) const;
    // int points(const std::string&level);
};