#pragma once
#include "MeritListModel.h"

struct ExportMerit{
    MeritListModel* model;
    QString examTitle;
    School::Return_Grade grade;
    QMap<QString,int>gradesCount;
    QMap<QString,double>subjectMarks;
    QMap<QString,QMap<QString,int>>subjectGradeCount;
    QMap<QString,int>subjectCount;

    double totalMarks;
    int totalPoints;
    int allSubjects;
    QVector<QString>gradesOrder;
};