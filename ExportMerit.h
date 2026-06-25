#pragma once
#include "MeritListModel.h"

struct SubjectStudent
{
    QString adm;
    QString name;
    QString gender;
    QString level;
    double marks;
};
struct ExportMerit{
    MeritListModel* model;
    QString examTitle;
    School::Return_Grade grade;
    QMap<QString,int>gradesCount;
    QMap<QString,double>subjectMarks;
    QMap<QString,QMap<QString,int>>subjectGradeCount;
    QMap<QString,int>subjectCount;
    //best 3 learners per subject
    QMap<QString,QVector<SubjectStudent>>bestscorers;

    double totalMarks;
    int totalPoints;
    int allSubjects;
    QVector<QString>gradesOrder;
};