#pragma once
#include<QAbstractListModel>
#include"School.pb.h"
#include<vector>

using School::Exam;

class ExamListModel:public QAbstractListModel{
    Q_OBJECT
    public:
        explicit ExamListModel(QObject* parent=nullptr);

        int rowCount(const QModelIndex& index=QModelIndex())const override;
        QVariant data(const QModelIndex& index,int role)const override;
        void setExams(const std::vector<Exam>& exams);
        void clear();

        const Exam& getExamAt(int row)const;
        int getIndexByName(const std::string& name)const;
    private:
        std::vector<Exam>m_exams;
};