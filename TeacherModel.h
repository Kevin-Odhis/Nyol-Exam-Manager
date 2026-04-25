#pragma once
#include <QAbstractListModel>
#include<vector>
#include"School.pb.h"

using School::Teacher;

class TeacherModel:public QAbstractListModel{
    Q_OBJECT
    public:
        explicit TeacherModel(QObject* parent=nullptr);
        int rowCount(const QModelIndex& index=QModelIndex())const override;
        QVariant data(const QModelIndex& index, int role)const override;
        void setTeachers(const std::vector<Teacher>& teachers);
        void clear();
        const Teacher& getTeacherAt(int row)const;
        int getTeacherByCode(int code)const;
    private:
        std::vector<Teacher>m_teachers;
};
