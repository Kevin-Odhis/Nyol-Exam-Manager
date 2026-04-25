#include"TeacherModel.h"
#include<QString>

TeacherModel::TeacherModel(QObject* parent)
    :QAbstractListModel(parent){
}
int TeacherModel::rowCount(const QModelIndex& index)const{
    if(index.isValid()){
        return 0;
    }
    return static_cast<int>(m_teachers.size());
}
QVariant TeacherModel::data(const QModelIndex& index, int role)const{
    if(!index.isValid())return {};
    int row=index.row();
    if(row<0||row>=static_cast<int>(m_teachers.size()))return {};

    const Teacher& t=m_teachers[row];
    if(role==Qt::DisplayRole){
        return QString("%1 (Code: %2)")
        .arg(QString::fromStdString(t.name()))
        .arg(t.code());
    }
    else if(role==Qt::UserRole){
        return t.code();
    }
    else{
        return {};
    }
}
void TeacherModel::setTeachers(const std::vector<Teacher>& teachers){
    beginResetModel();
    m_teachers=teachers;
    endResetModel();
}
void TeacherModel::clear(){
    beginResetModel();
    m_teachers.clear();
    endResetModel();
}
const Teacher& TeacherModel::getTeacherAt(int row)const{
    Q_ASSERT(row>=0 && row<static_cast<int>(m_teachers.size()));
    return m_teachers[row];
}
int TeacherModel::getTeacherByCode(int code)const{
    for(int i=0;i<static_cast<int>(m_teachers.size());++i){
        if(m_teachers[i].code()==code){
            return i;
        }
    }
    return -1;
}