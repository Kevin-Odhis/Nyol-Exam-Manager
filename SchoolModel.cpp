#include"SchoolModel.h"
#include<QString>

SchoolModel::SchoolModel(QObject* parent):QAbstractListModel(parent){}
int SchoolModel::rowCount(const QModelIndex& parent)const{
    if(parent.isValid())return 0;
    return static_cast<int>(m_schools.size());
}
QVariant SchoolModel::data(const QModelIndex& index,int role)const{
    if(!index.isValid())return {};
    int row=index.row();
    if(row<0||row>=static_cast<int>(m_schools.size()))return{};
    const School::school& sch=m_schools[row];
    if(role==Qt::DisplayRole){
        return QString::fromStdString(sch.school_id());
    }
    else if(role==Qt::UserRole){
        return QString::fromStdString(sch.school_id());
    }
    else{
        return {};
    }
}
void SchoolModel::setSchools(const std::vector<School::school>& schools){
    beginResetModel();
    m_schools=schools;
    endResetModel();
}
const School::school& SchoolModel::getSchoolAt(int row)const{
    Q_ASSERT(row>=0 && row<static_cast<int>(m_schools.size()));
    return m_schools[row];
}
int SchoolModel::getIndexByName(const std::string& name)const{
    for(int i=0;i<static_cast<int>(m_schools.size());++i){
        if(m_schools[i].school_id()==name) return i;
    }
    return -1;
}