#include "Student.h"

void Student::validateScore(float score)
{
    if (score < 0.0f || score > 10.0f)
    {
        throw std::invalid_argument("Score must be between 0 and 10.");
    }
}

Student::Student() : _id(""), _name(""), _math(0.0f), _literature(0.0f)
{
    ++InstanceCount;
}

Student::Student(const std::string &id, const std::string &name, float math, float literature)
    : _id(id), _name(name), _math(math), _literature(literature)
{
    validateScore(_math);
    validateScore(_literature);
    ++InstanceCount;
}

Student::Student(const Student &other) : Student(other._id, other._name, other._math, other._literature) {}

Student::~Student()
{
    --InstanceCount;
}

float Student::CalcGPA() const
{
    return (_math + _literature) / 2.0f;
}

std::string Student::Rank() const
{
    float gpa = CalcGPA();
    if (gpa >= 8.0f)
        return "Gioi";
    if (gpa >= 6.5f)
        return "Kha";
    if (gpa >= 5.0f)
        return "Trung binh";
    return "Yeu";
}

std::string Student::ToString() const
{
    std::ostringstream oss;
    oss << "ID: " << _id
        << " | Name: " << _name
        << " | Math: " << _math
        << " | Literature: " << _literature
        << " | GPA: " << CalcGPA()
        << " (" << Rank() << ")";
    return oss.str();
}

Student *Student::Parse(std::string line)
{
    std::vector<std::string> tokens = Tokenizer::Parse(line, ", ");
    if (tokens.size() == 1 && !tokens[0].empty())
    {
        return new Student("", tokens[0], 0.0f, 0.0f);
    }
    if (tokens.size() == 4)
    {
        std::string id = tokens[0];
        std::string name = tokens[1];
        float math = std::stof(tokens[2]);
        float literature = std::stof(tokens[3]);

        return new Student(id, name, math, literature);
    }

    throw std::invalid_argument("Invalid student format.");
}

std::istream &operator>>(std::istream &inp, Student &st)
{
    std::string id, name;
    float math, literature;

    if (inp >> id && std::getline(inp >> std::ws, name) && (inp >> math >> literature))
    {
        if (math < 0.0f || math > 10.0f || literature < 0.0f || literature > 10.0f)
        {
            inp.setstate(std::ios::failbit);
            return inp;
        }
        st._id = id;
        st._name = name;
        st._math = math;
        st._literature = literature;
    }
    else
    {
        inp.setstate(std::ios::failbit);
    }

    return inp;
}

std::ostream &operator<<(std::ostream &out, const Student &st)
{
    out << st.ToString();
    return out;
}
