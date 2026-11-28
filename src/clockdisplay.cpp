#include "clockdisplay.h"
#include <QFontMetrics>
#include <QResizeEvent>
ClockDisplay::ClockDisplay(QWidget *parent): QLabel(parent) {
 setSizePolicy(QSizePolicy::Ignored,QSizePolicy::Ignored);
 setAlignment(Qt::AlignCenter);
 setMinimumSize(0,45);
}
void ClockDisplay::setClockText(const QString &value) {
 if(text()!=value) {setText(value);fitText();}
}
void ClockDisplay::fitText() {
 if(text().isEmpty()) return;
 const QRect available=contentsRect().adjusted(8,4,-8,-4);
 QFont f=font(); f.setFamily("monospace"); f.setStyleHint(QFont::Monospace); f.setWeight(QFont::Bold);
 int low=1, high=512, best=1;
 while(low<=high){ int mid=(low+high)/2;f.setPixelSize(mid);QFontMetrics fm(f);if(fm.horizontalAdvance(text())<=available.width() && fm.height()<=available.height()){best=mid;low=mid+1;} else high=mid-1; }
 f.setPixelSize(best);if(font()!=f)setFont(f);
}
void ClockDisplay::resizeEvent(QResizeEvent *event){QLabel::resizeEvent(event);fitText();}
