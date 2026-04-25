#pragma once
#include<QAbstractListModel>
#include<map>
#include"School.pb.h"

using School::Student;

class StudentModel:public QAbstractListModel{
    Q_OBJECT
    public:
        explicit StudentModel(QObject* parent=nullptr);
        int rowCount(const QModelIndex& index=QModelIndex())const override;
        void setStudents(const std::map<std::string,Student>& studntvec);
        const Student* GetStudentByAdmn(const std::string& adm)const;
        QVariant data(const QModelIndex& index,int role)const override;
        
    private:
    std::map<std::string,Student>m_students;

};