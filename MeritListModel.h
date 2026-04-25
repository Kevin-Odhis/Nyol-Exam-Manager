#pragma once
#include<QAbstractTableModel>
#include"Studentmerit.h"
#include<unordered_map>
#include"School.pb.h"

class MeritListModel:public QAbstractTableModel{
    Q_OBJECT
    public:
        MeritListModel(QObject* parent=nullptr,const std::string& catego="");
        int rowCount(const QModelIndex& parent=QModelIndex())const override;
        int columnCount(const QModelIndex& parent=QModelIndex())const override;
        QVariant data(const QModelIndex& index,int role)const override;
        QVariant headerData(int section,Qt::Orientation orientation,int role)const override;

        void setSubject_order();
        void setStudents(const std::vector<Studentmerit>& studevec);
        void clear();
        double gradeMean()const;
        void setExam(const std::string& exam);
        void setGrade(const School::Return_Grade& grade);
        const School::Return_Grade& getCurrentGrade()const;
        std::string getExamName()const;
        const Studentmerit& getStudentAt(int index)const;
        int getindexbyUPI(const std::string& upi)const;
        void SetSubjectOrder(const std::vector<std::pair<int,std::string>>& order);
        
    private:
        
        std::vector<Studentmerit>m_students;
        std::unordered_map<std::string,QString>subjectheader;

        std::vector<std::pair<int,std::string>>subject_order;
        std::string exam_name;
        School::Return_Grade current_grade;
        std::string s_category;
};