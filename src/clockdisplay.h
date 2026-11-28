#pragma once
#include <QLabel>
class ClockDisplay : public QLabel {
public:
 explicit ClockDisplay(QWidget *parent=nullptr);
 void setClockText(const QString &text);
 void fitText();
protected:
 void resizeEvent(QResizeEvent *event) override;
};
