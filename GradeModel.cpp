#include"GradeModel.h"
#include<QString>

GradeModel::GradeModel(QObject* parent):QAbstractListModel(parent){}
int GradeModel::rowCount(const QModelIndex& parent)const{
    if(parent.isValid())return 0;
    return static_cast<int>(m_grades.size());
}
QVariant GradeModel::data(const QModelIndex& index,int role)const{
    if(!index.isValid())return {};
    int row=index.row();
    if(row<0||row>=static_cast<int>(m_grades.size()))return{};
    const Return_Grade& gr=m_grades[row];
    if(role==Qt::DisplayRole){
        return QString::fromStdString(gr.name());
    }
    else if(role==Qt::UserRole){
        return gr.grade_teacher_code();
    }
    else{
        return {};
    }
}
void GradeModel::setGrades(const std::vector<Return_Grade>& grades){
    beginResetModel();
    m_grades=grades;
    endResetModel();
}
void GradeModel::clear(){
    beginResetModel();
    m_grades.clear();
    endResetModel();
}
const Return_Grade& GradeModel::getGradeAt(int row)const{
    Q_ASSERT(row>=0 && row<static_cast<int>(m_grades.size()));
    return m_grades[row];
}
int GradeModel::getGradeByName(const std::string& name)const{
    for(int i=0;i<static_cast<int>(m_grades.size());++i){
        if(m_grades[i].name()==name) return i;
    }
    return -1;
}