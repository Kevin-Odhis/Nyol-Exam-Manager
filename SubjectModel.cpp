#include<QString>
#include"SubjectModel.h"

SubjectModel::SubjectModel(QObject* parent,const std::string& catego):category{catego},QAbstractListModel(parent){setSubjects();}
int SubjectModel::rowCount(const QModelIndex& index)const{
    if(index.isValid())return 0;
    return static_cast<int>(m_subjects.size());
}
QVariant SubjectModel::data(const QModelIndex& index,int role)const{
    if(!index.isValid())return QVariant();
    int row=index.row();
    if(row<0||row>static_cast<int>(m_subjects.size())) return {};

    const QPair<int,QString>& subje=m_subjects[row];
    if(role==Qt::DisplayRole){
        return subje.second;
    }
    else if(role==Qt::UserRole){
        return subje.first;
    }
    else{
        return {};
    }
}
const QString& SubjectModel::getAt(int row)const{
     Q_ASSERT(row>=0 && row<static_cast<int>(m_subjects.size()));
     return m_subjects[row].second;
}
void SubjectModel::setSubjects(){
    if(category=="JUNIOR"){
         m_subjects={{901,"English"},{1,"English Language Activities"},
        {902,"Kiswahili"},{2,"Kiswahili Language Activities"},{903,"Mathematics"},
        {3,"Mathematical Activities"},{905,"Integrated Science"},{905,"Science & Technology"},
        {906,"Agriculture"},{906,"Agriculture & Nutrition"},{907,"Social Studies"},
        {908,"Christian Religious Education"},{911,"Creative Arts & Sports"},{912,"Pre-technical Studies"},
        {5,"Environmental Activities"},{6,"Creative Activities"},
        {7,"Christian Religious Education Activities"},{8,"Language Activities"},{9,"Reading Activities"}};
    }else{
         m_subjects={{101,"English"},{102,"Kiswahili"},{121,"Mathematics"},{231,"Biology"},{232,"Physics"},
        {233,"Chemistry"},{311,"History and Government"},{312,"Geography"},{313,"Christian Religious Education"},
        {443,"Agriculture"},{565,"Business Studies"}};
    }
   
}
