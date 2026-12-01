#include "calibrationtab.h"

#include <QtGui/QGuiApplication>
#include <QtGui/QStyleHints>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QTableWidgetItem>

#include "util.h"

using namespace Qt::StringLiterals;

CalibrationTab::CalibrationTab(DensInterface *densInterface, QWidget *parent)
    : QWidget{parent}
    , densInterface_(densInterface)
{
}

CalibrationTab::~CalibrationTab()
{
}

void CalibrationTab::updateLineEditDirtyState(QLineEdit *lineEdit, int value)
{
    if (!lineEdit) { return; }

    const QLocale locale = util::numberLocale();

    if (lineEdit->text().isNull() || lineEdit->text().isEmpty()
        || lineEdit->text() == locale.toString(value)) {
        lineEdit->setStyleSheet(styleSheet());
    } else {
        if (QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark) {
            lineEdit->setStyleSheet(u"QLineEdit { background-color: darkslategrey; }"_s);
        } else {
            lineEdit->setStyleSheet(u"QLineEdit { background-color: lightgoldenrodyellow; }"_s);
        }
    }
}

namespace
{

bool compareFloats(const QString &fieldText, float value, int prec)
{
    const QLocale locale = util::numberLocale();

    if (fieldText.isNull() || fieldText.isEmpty()) {
        return true;
    }

    const float fieldValue = locale.toFloat(fieldText);

    if (prec < 0) {
        return fieldValue == locale.toFloat(locale.toString(value));
    } else {
        return locale.toString(fieldValue, 'f', prec) == locale.toString(value, 'f', prec);
    }
}

}

void CalibrationTab::updateLineEditDirtyState(QLineEdit *lineEdit, float value, int prec)
{
    if (!lineEdit) { return; }

    if (compareFloats(lineEdit->text(), value, prec)) {
        lineEdit->setStyleSheet(styleSheet());
    } else {
        if (QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark) {
            lineEdit->setStyleSheet(u"QLineEdit { background-color: darkslategrey; }"_s);
        } else {
            lineEdit->setStyleSheet(u"QLineEdit { background-color: lightgoldenrodyellow; }"_s);
        }
    }
}

void CalibrationTab::updateItemDirtyState(QTableWidgetItem *item, float value, int prec)
{
    if (!item) { return; }

    if (compareFloats(item->text(), value, prec)) {
        item->setBackground(QBrush());
    } else {
        if (QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark) {
            item->setBackground(QBrush(QColor(47, 79, 79)));
        } else {
            item->setBackground(QBrush(QColor(250, 250, 210)));
        }
    }
}
