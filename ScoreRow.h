#pragma once
#include<QHBoxLayout>
#include<QLabel>
#include<QLineEdit>
#include<QDoubleSpinBox>

struct ScoreRow{
    QHBoxLayout* layout{};
    QLabel* name{};
    QLineEdit* score{};
    QLabel* upi{};
};
