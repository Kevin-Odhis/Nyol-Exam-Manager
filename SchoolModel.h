#pragma once
#include<QAbstractListModel>
#include"School.pb.h"
#include<vector>

class SchoolModel:public QAbstractListModel{
    Q_OBJECT
    public:
        explicit SchoolModel(QObject* parent=nullptr);

        int rowCount(const QModelIndex& index=QModelIndex())const override;
        QVariant data(const QModelIndex& index,int role)const override;
        void setSchools(const std::vector<School::school>& schools);

        const School::school& getSchoolAt(int row)const;
        int getIndexByName(const std::string& name)const;
    private:
        std::vector<School::school>m_schools;
}; 
