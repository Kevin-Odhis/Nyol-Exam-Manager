#pragma once
#include <QString>
struct TermDates{
    bool include_dates{false};
    bool show_rank{false};
    QString start_date;
    QString closing_date;
};