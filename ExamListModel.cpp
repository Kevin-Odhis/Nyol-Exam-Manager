#include "ExamListModel.h"
#include<QString>

ExamListModel::ExamListModel(QObject* parent):QAbstractListModel(parent){}
int ExamListModel::rowCount(const QModelIndex& parent)const{
    if(parent.isValid())return 0;
    return static_cast<int>(m_exams.size());
}
QVariant ExamListModel::data(const QModelIndex& index,int role)const{
    if(!index.isValid())return QVariant();
    int row=index.row();

    if(row<0||row>=static_cast<int>(m_exams.size()))return QVariant();

    const Exam& exam=m_exams[row];
    if(role==Qt::DisplayRole){
        return QString::fromStdString(exam.exam_name());
    }
    else if(role==Qt::UserRole){
        return exam.analysed();
    }
    else{return {};}
}
void ExamListModel::setExams(const std::vector<Exam>& exams){
    beginResetModel();
    m_exams=exams;
    endResetModel();
}
void ExamListModel::clear(){
beginResetModel();
m_exams.clear();
endResetModel();
}
const Exam& ExamListModel::getExamAt(int row)const{

    Q_ASSERT(row>=0 && row<static_cast<int>(m_exams.size()));
    return m_exams[row];
}
int ExamListModel::getIndexByName(const std::string& name)const{
    for(int i=0;i<static_cast<int>(m_exams.size());++i){
        if(m_exams[i].exam_name()==name)return i;
    }
    return -1;
}