#pragma once
#include<QString>

struct Invoice{
    QString invoiceNumber;
    QString date;
    QString dueDate;

    QString fromName;
    QString fromPhone;
    QString toName;

    QString description;
    double amount;
};
struct Receipt{
    QString receiptNumber;
    QString date;
     
    QString receivedFrom;
    double amount;

    QString paymentMethod;
    QString mpesaCode;
    QString senderName;

    QString description;
};
