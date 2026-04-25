#pragma once
#include<QAbstractListModel>
#include<vector>
#include"School.pb.h"

using School::Return_Grade;

class GradeModel:public QAbstractListModel{
    Q_OBJECT
    public:
        explicit GradeModel(QObject* parent=nullptr);
        int rowCount(const QModelIndex& index=QModelIndex())const override;
        QVariant data(const QModelIndex& index,int role)const override;
        void setGrades(const std::vector<Return_Grade>& grades);
        void clear();
        const Return_Grade& getGradeAt(int row)const;
        int getGradeByName(const std::string& name)const;
    private:
        std::vector<Return_Grade>m_grades;
};