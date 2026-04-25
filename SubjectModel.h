#pragma once
#include<QAbstractListModel>
#include<QPair>
#include<QString>
#include<QVector>

class SubjectModel:public QAbstractListModel{
    Q_OBJECT
    public:
        SubjectModel(QObject* parent=nullptr,const std::string& catego="");
        int rowCount(const QModelIndex& index=QModelIndex())const override;
        QVariant data(const QModelIndex& index,int role)const override;
        const QString& getAt(int row)const;
        void setSubjects();
    private:
        std::string category;
        QVector<QPair<int,QString>>m_subjects;
};