#include"StudentModel.h"
#include<iterator>

StudentModel::StudentModel(QObject* parent):QAbstractListModel(parent){}
int StudentModel::rowCount(const QModelIndex& index)const{
    if(index.isValid()) return 0;
    return static_cast<int>(m_students.size());
}
void StudentModel::setStudents(const std::map<std::string,Student>& studevec){
    beginResetModel();
    m_students=studevec;
    endResetModel();
}
const Student* StudentModel::GetStudentByAdmn(const std::string& adm)const{
    auto it=m_students.find(adm);
    if(it!=m_students.end())return &it->second;
    return nullptr;
}
QVariant StudentModel::data(const QModelIndex& index, int role)const{
    if(!index.isValid()) return{};
    int row=index.row();
    if(row<0&&row>=static_cast<int>(m_students.size()))return {};

    auto it=std::next(m_students.begin(),row);
    const Student& stude=it->second;
    if(role==Qt::DisplayRole){
        return QString("%1 (%2) %3")
        .arg(QString::fromStdString(stude.upi_no()))
        .arg(QString::fromStdString(stude.name()))
        .arg(QString::fromStdString(stude.grade()));
    }else if(role==Qt::UserRole){
        return QString::fromStdString(stude.upi_no());
    }else{
        return {};
    }
}