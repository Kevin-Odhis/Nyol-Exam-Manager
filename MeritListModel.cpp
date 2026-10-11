#include "MeritListModel.h"
#include <QString>

MeritListModel::MeritListModel(QObject *parent, const std::string &catego) : QAbstractTableModel(parent), s_category(catego) { setSubject_order(); }

int MeritListModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return {};
    return static_cast<int>(m_students.size());
}
int MeritListModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return {};
    return 3 + static_cast<int>(subject_order.size()) + 4;
}
void MeritListModel::setSubject_order()
{
    if (s_category == "JUNIOR")
    {
        subjectheader = {{"English", "ENG"}, {"Kiswahili", "KISW"}, {"Mathematics", "MATH"}, 
        {"Integrated Science", "I-SCI"}, {"Agriculture", "AGR"}, {"Social Studies", "SST"}, 
        {"Christian Religious Education", "CRE"}, {"Creative Arts & Sports", "CAS"}, 
        {"Pre-technical Studies", "PRE-TEC"}, {"Environmental Activities", "ENV"}, 
        {"English Language Activities", "ENG"}, {"Mathematical Activities", "MATH"}, 
        {"Science & Technology", "SC&TECH"}, {"Christian Religious Education Activities", "CRE"}, 
        {"Creative Activities", "CA"}, {"Agriculture & Nutrition", "AGR-NT"}, {"Kiswahili Language Activities", "KISW"},
        {"Language Activities","LANG"},{"Reading Activities","READ"}};
    }
    else
    {
        subjectheader = {{"English", "ENG"}, {"Kiswahili", "KISW"}, {"Biology", "BIO"}, {"Physics", "PHY"}, {"Chemistry", "CHEM"}, {"History and Government", "HST"}, {"Geography", "GEO"}, {"Christian Religious Education", "CRE"}, {"Agriculture", "AGR"}, {"Business Studies", "BST"}, {"Mathematics", "MAT"}};
    }
}

QVariant MeritListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= rowCount() || index.column() >= columnCount())
        return QVariant();

    int col = index.column();
    int row = index.row();

    const Studentmerit &stude = m_students[row];

    if (role == Qt::DisplayRole)
    {
        if (col == 0)
            return QString::fromStdString(stude.upi);
        if (col == 1)
            return QString::fromStdString(stude.name);
        if (col == 2)
            return (QString::fromStdString(stude.sex) == "Male") ? "M" : "F";

        int subcol = col - 3; // subject columns start at 3
        if (subcol >= 0 && subcol < static_cast<int>(subject_order.size()))
        {
            std::string subname = subject_order[subcol].second;
            if (s_category == "SECONDARY")
            {
                for (const auto &s : stude.subjects)
                {
                    if (subname == s.subject)
                    {
                        if (s.marks == -1)
                            return "X";
                        return QString::number(s.marks) + QString::fromStdString(s.level);
                    }
                }
                return QVariant();
            }
            else
            {
                for (const auto &s : stude.subjects)
                {
                    if (subname == s.subject)
                    {
                        return s.marks == -1 ? "X" : QString::number(s.marks) + QString::fromStdString(s.level);
                    }
                }
                return QVariant();
            }
        }
        int extraCol = col - 3 - static_cast<int>(subject_order.size());
        if (current_grade.level() == School::Category::JUNIOR || s_category == "SECONDARY")
        {
            switch (extraCol)
            {
            case 0:
                return stude.total_marks(s_category);
            case 1:
                return stude.total_points(s_category);
            case 2:
                return (stude.t_points > 0) ? QString::fromStdString(stude.average_level(s_category).first) : "X";
            case 3:
                return stude.rank;
            }
        }
        else
        {
            switch (extraCol)
            {
            case 0:
                return stude.total_marks(s_category);
            // case 1: return stude.total_points();
            case 1:
                return QString::fromStdString(stude.average_level(s_category).first);
            case 2:
                return stude.rank;
            }
        }
    }
    else if (role == Qt::UserRole)
    {
        if (index.row() >= static_cast<int>(m_students.size()))
        {
            return QVariant();
        }
        int subcol = col - 3;
        if (subcol >= 0 && subcol < static_cast<int>(subject_order.size()))
        {
            std::string subname = subject_order[subcol].second;
            for (const auto &s : stude.subjects)
            {
                if (subname == s.subject)
                {
                    return QString::fromStdString(s.level);
                }
            }
        }
        return QVariant();
    }
    return QVariant();
}
QVariant MeritListModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();

    if (orientation == Qt::Horizontal)
    {
        if (section == 0)
            return "ADM";
        if (section == 1)
            return "NAME";
        if (section == 2)
            return "SEX";

        int subcol = section - 3;
        if (subcol >= 0 && subcol < static_cast<int>(subject_order.size()))
        {
            std::string subj = subject_order[subcol].second;
            auto it = subjectheader.find(subj);
            if (it != subjectheader.end())
                return it->second;
            return QVariant();
        }
        int rcol = section - 3 - static_cast<int>(subject_order.size());
        if (current_grade.level() == School::Category::JUNIOR)
        {
            switch (rcol)
            {
            case 0:
                return "T.MARKS";
            case 1:
                return "PTS";
            case 2:
                return "LVL";
            case 3:
                return "POS";
            default:
                return QVariant();
            }
        }
        else if (s_category == "SECONDARY")
        {
            switch (rcol)
            {
            case 0:
                return "T.MARKS";
            case 1:
                return "PTS";
            case 2:
                return "GRD";
            case 3:
                return "POS";
            default:
                return QVariant();
            }
        }
        else
        {
            switch (rcol)
            {
            case 0:
                return "T.MARKS";
            // case 1:
            //   return "PTS";
            case 1:
                return "LVL";
            case 2:
                return "POS";
            default:
                return QVariant();
            }
        }
    }
    if (orientation == Qt::Vertical)
    {
        return section + 1;
    }
    return QVariant();
}
void MeritListModel::setStudents(const std::vector<Studentmerit> &studevec)
{
    beginResetModel();
    m_students = studevec;

    if (s_category == "SECONDARY")
    {
        for (auto &s : m_students)
        {
            int subjectCount = 0;
            for (const auto &sub : s.subjects)
            {
                if (sub.marks >= 0)
                    subjectCount++;
            }
            s.t_marks = s.total_marks(s_category);
            if (subjectCount < 7)
            {
                s.t_points = -1;
            }
            else
            {
                s.t_points = s.total_points(s_category);
            }
        }
    }
    else if (current_grade.level() == School::Category::JUNIOR)
    {
        for (auto &s : m_students)
        {
            int subjectCount = 0;
            for (const auto &sub : s.subjects)
            {
                if (sub.marks >= 0)
                    subjectCount++;
            }
            s.t_marks = s.total_marks(s_category);
            if (subjectCount < 9)
            {
                s.t_points = -1;
            }
            else
            {
                s.t_points = s.total_points(s_category);
            }
        }
    }
    else
    {
        for (auto &s : m_students)
        {
            s.t_marks = s.total_marks(s_category);
        }
    }

    if (current_grade.level() == School::Category::JUNIOR || s_category == "SECONDARY")
    {
        std::sort(m_students.begin(), m_students.end(), [this](const Studentmerit &a, const Studentmerit &b)
                  {
            if(a.t_points!=b.t_points)return a.t_points>b.t_points;
            return a.t_marks>b.t_marks; });
    }
    else
    {
        std::sort(m_students.begin(), m_students.end(), [this](const Studentmerit &a, const Studentmerit &b)
                  { return a.t_marks > b.t_marks; });
    }
    // assign ranks

    if (current_grade.level() == School::Category::JUNIOR || s_category == "SECONDARY")
    {
        int currentrank = 1;
        for (size_t i = 0; i < m_students.size(); ++i)
        {
            if (i > 0 && m_students[i].t_points == m_students[i - 1].t_points && m_students[i].t_points > 0)
            {
                m_students[i].rank = m_students[i - 1].rank;
            }
            else
            {
                m_students[i].rank = currentrank;
            }
            ++currentrank;
        }
    }
    else
    {
        int currentrank = 1;
        for (size_t i = 0; i < m_students.size(); ++i)
        {
            if (i > 0 && m_students[i].t_marks == m_students[i - 1].t_marks)
            {
                m_students[i].rank = m_students[i - 1].rank;
            }
            else
            {
                m_students[i].rank = currentrank;
            }
            ++currentrank;
        }
    }
    endResetModel();
}
void MeritListModel::clear()
{
    beginResetModel();
    m_students.clear();
    endResetModel();
}
double MeritListModel::gradeMean() const
{
    if (m_students.empty())
        return 0.0;
    double total{};
    int count{};
    for (const auto &stude : m_students)
    {
        total += stude.total_points(s_category);
        count++;
    }
    return count > 0 ? total / static_cast<double>(count) : 0.0;
}
void MeritListModel::setExam(const std::string &exam)
{
    exam_name = exam;
}
void MeritListModel::setGrade(const School::Return_Grade &grade)
{
    current_grade = grade;
}
const School::Return_Grade &MeritListModel::getCurrentGrade() const
{
    return current_grade;
}
std::string MeritListModel::getExamName() const
{
    return exam_name;
}
const Studentmerit &MeritListModel::getStudentAt(int index) const
{
    Q_ASSERT(index >= 0 && index < static_cast<int>(m_students.size()));
    return m_students[index];
}
int MeritListModel::getindexbyUPI(const std::string &upi) const
{
    for (size_t i = 0; i < m_students.size(); ++i)
    {
        if (m_students[i].upi == upi)
            return static_cast<int>(i);
    }
    return -1;
}
void MeritListModel::SetSubjectOrder(const std::vector<std::pair<int, std::string>> &order)
{
    beginResetModel();
    subject_order = order;
    // sorting
    std::sort(subject_order.begin(), subject_order.end(), [](const std::pair<int, std::string> &a, const std::pair<int, std::string> &b)
              { return a.first < b.first; });
    endResetModel();
}