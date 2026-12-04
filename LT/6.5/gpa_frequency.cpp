#include "gpa_frequency.h"
#include <algorithm>
#include <ostream>
#include <utility>

void printGpaCounts(const std::vector<Student> &students, std::ostream &output)
{
    std::vector<double> gpas;
    gpas.reserve(students.size());
    for (const Student &student : students)
    {
        gpas.push_back(student.gpa);
    }

    std::sort(gpas.begin(), gpas.end());
    gpas.erase(std::unique(gpas.begin(), gpas.end()), gpas.end());

    std::vector<std::pair<double, int>> counts;
    for (double gpa : gpas)
    {
        int count = static_cast<int>(std::count_if(students.begin(), students.end(), [gpa](const Student &student) {
            return student.gpa == gpa;
        }));
        counts.push_back(std::make_pair(gpa, count));
    }

    std::stable_sort(counts.begin(), counts.end(), [](const std::pair<double, int> &left, const std::pair<double, int> &right) {
        return left.second > right.second;
    });

    for (const std::pair<double, int> &entry : counts)
    {
        output << "GPA " << entry.first << ": " << entry.second << " students.\n";
    }
}
