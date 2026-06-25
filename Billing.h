#pragma once
#include<QString>

struct Invoice{
    QString invoiceNumber;
    QString date;
    QString dueDate;
    long long timediff;

    QString fromName;
    QString fromPhone;
    QString toName;
    int billingYear;
    QString status;

    QString description;
    double amount;
};
struct Receipt{
    QString receiptNumber;
    QString date;
    QString invoiceNumber;
     
    QString receivedFrom;
    double amount;
    QString amountInWords;

    QString paymentMethod;
    QString transactionCode;
    QString senderName;
    QString description;
};