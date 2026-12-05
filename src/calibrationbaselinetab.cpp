#include "calibrationbaselinetab.h"
#include "ui_calibrationbaselinetab.h"

#include <QtWidgets/QMessageBox>
#include <QDebug>

#include "gaincalibrationdialog.h"
#include "slopecalibrationdialog.h"
#include "util.h"

CalibrationBaselineTab::CalibrationBaselineTab(DensInterface *densInterface, QWidget *parent)
    : CalibrationTab(densInterface, parent)
    , ui(new Ui::CalibrationBaselineTab)
{
    ui->setupUi(this);

    // Densitometer interface update signals
    connect(densInterface_, &DensInterface::connectionOpened, this, &CalibrationBaselineTab::onConnectionOpened);
    connect(densInterface_, &DensInterface::connectionClosed, this, &CalibrationBaselineTab::onConnectionClosed);
    connect(densInterface_, &DensInterface::densityReading, this, &CalibrationBaselineTab::onDensityReading);
    connect(densInterface_, &DensInterface::calLightResponse, this, &CalibrationBaselineTab::onCalLightResponse);
    connect(densInterface_, &DensInterface::calGainResponse, this, &CalibrationBaselineTab::onCalGainResponse);
    connect(densInterface_, &DensInterface::calSlopeResponse, this, &CalibrationBaselineTab::onCalSlopeResponse);
    connect(densInterface_, &DensInterface::calReflectionResponse, this, &CalibrationBaselineTab::onCalReflectionResponse);
    connect(densInterface_, &DensInterface::calTransmissionResponse, this, &CalibrationBaselineTab::onCalTransmissionResponse);

    // Calibration UI signals
    connect(ui->calGetAllPushButton, &QPushButton::clicked, this, &CalibrationBaselineTab::onCalGetAllValues);
    connect(ui->lightGetPushButton, &QPushButton::clicked, densInterface_, &DensInterface::sendGetCalLight);
    connect(ui->lightSetPushButton, &QPushButton::clicked, this, &CalibrationBaselineTab::onCalLightSetClicked);
    connect(ui->gainCalPushButton, &QPushButton::clicked, this, &CalibrationBaselineTab::onCalGainCalClicked);
    connect(ui->gainGetPushButton, &QPushButton::clicked, densInterface_, &DensInterface::sendGetCalGain);
    connect(ui->gainSetPushButton, &QPushButton::clicked, this, &CalibrationBaselineTab::onCalGainSetClicked);
    connect(ui->slopeGetPushButton, &QPushButton::clicked, densInterface_, &DensInterface::sendGetCalSlope);
    connect(ui->slopeSetPushButton, &QPushButton::clicked, this, &CalibrationBaselineTab::onCalSlopeSetClicked);
    connect(ui->reflGetPushButton, &QPushButton::clicked, densInterface_, &DensInterface::sendGetCalReflection);
    connect(ui->reflSetPushButton, &QPushButton::clicked, this, &CalibrationBaselineTab::onCalReflectionSetClicked);
    connect(ui->tranGetPushButton, &QPushButton::clicked, densInterface_, &DensInterface::sendGetCalTransmission);
    connect(ui->tranSetPushButton, &QPushButton::clicked, this, &CalibrationBaselineTab::onCalTransmissionSetClicked);
    connect(ui->slopeCalPushButton, &QPushButton::clicked, this, &CalibrationBaselineTab::onSlopeCalibrationTool);

    // Calibration (measurement light) field validation
    ui->reflLightLineEdit->setValidator(util::createIntValidator(1, 128, this));
    ui->tranLightLineEdit->setValidator(util::createIntValidator(1, 128, this));
    connect(ui->reflLightLineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalLightTextChanged);
    connect(ui->tranLightLineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalLightTextChanged);

    // Calibration (gain) field validation
    ui->med0LineEdit->setValidator(util::createFloatValidator(22.0, 27.0, 6, this));
    ui->med1LineEdit->setValidator(util::createFloatValidator(22.0, 27.0, 6, this));
    ui->high0LineEdit->setValidator(util::createFloatValidator(360.0, 440.0, 6, this));
    ui->high1LineEdit->setValidator(util::createFloatValidator(360.0, 440.0, 6, this));
    ui->max0LineEdit->setValidator(util::createFloatValidator(8500.0, 9900.0, 6, this));
    ui->max1LineEdit->setValidator(util::createFloatValidator(9100.0, 10700.0, 6, this));
    connect(ui->med0LineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalGainTextChanged);
    connect(ui->med1LineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalGainTextChanged);
    connect(ui->high0LineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalGainTextChanged);
    connect(ui->high1LineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalGainTextChanged);
    connect(ui->max0LineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalGainTextChanged);
    connect(ui->max1LineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalGainTextChanged);

    // Calibration (slope) field validation
    ui->b0LineEdit->setValidator(util::createFloatValidator(-100.0, 100.0, 6, this));
    ui->b1LineEdit->setValidator(util::createFloatValidator(-100.0, 100.0, 6, this));
    ui->b2LineEdit->setValidator(util::createFloatValidator(-100.0, 100.0, 6, this));
    connect(ui->b0LineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalSlopeTextChanged);
    connect(ui->b1LineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalSlopeTextChanged);
    connect(ui->b2LineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalSlopeTextChanged);

    // Calibration (reflection density) field validation
    ui->reflLoDensityLineEdit->setValidator(util::createFloatValidator(0.0, 2.5, 2, this));
    ui->reflLoReadingLineEdit->setValidator(util::createFloatValidator(0.0, 500.0, 6, this));
    ui->reflHiDensityLineEdit->setValidator(util::createFloatValidator(0.0, 2.5, 2, this));
    ui->reflHiReadingLineEdit->setValidator(util::createFloatValidator(0.0, 500.0, 6, this));
    connect(ui->reflLoDensityLineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalReflectionTextChanged);
    connect(ui->reflLoReadingLineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalReflectionTextChanged);
    connect(ui->reflHiDensityLineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalReflectionTextChanged);
    connect(ui->reflHiReadingLineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalReflectionTextChanged);

    // Calibration (transmission density) field validation
    ui->tranLoReadingLineEdit->setValidator(util::createFloatValidator(0.0, 500.0, 6, this));
    ui->tranHiDensityLineEdit->setValidator(util::createFloatValidator(0.0, 5.0, 2, this));
    ui->tranHiReadingLineEdit->setValidator(util::createFloatValidator(0.0, 500.0, 6, this));
    connect(ui->tranLoReadingLineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalTransmissionTextChanged);
    connect(ui->tranHiDensityLineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalTransmissionTextChanged);
    connect(ui->tranHiReadingLineEdit, &QLineEdit::textChanged, this, &CalibrationBaselineTab::onCalTransmissionTextChanged);

    refreshButtonState();
}

CalibrationBaselineTab::~CalibrationBaselineTab()
{
    delete ui;
}

void CalibrationBaselineTab::setAdvancedCalibrationEditable(bool editable)
{
    editable_ = editable;
    refreshButtonState();
    onCalLightTextChanged();
    onCalGainTextChanged();
    onCalSlopeTextChanged();
    ui->slopeCalPushButton->setEnabled(editable_);
}

void CalibrationBaselineTab::setDensityPrecision(int precision)
{
    util::changeLineEditDecimals(ui->reflLoDensityLineEdit, precision);
    util::changeLineEditDecimals(ui->reflHiDensityLineEdit, precision);
    util::changeLineEditDecimals(ui->tranLoDensityLineEdit, precision);
    util::changeLineEditDecimals(ui->tranHiDensityLineEdit, precision);
    densPrecision_ = precision;
}

void CalibrationBaselineTab::clear()
{
    ui->reflLightLineEdit->clear();
    ui->tranLightLineEdit->clear();

    ui->low0LineEdit->clear();
    ui->low1LineEdit->clear();
    ui->med0LineEdit->clear();
    ui->med1LineEdit->clear();
    ui->high0LineEdit->clear();
    ui->high1LineEdit->clear();
    ui->max0LineEdit->clear();
    ui->max1LineEdit->clear();

    ui->b0LineEdit->clear();
    ui->b1LineEdit->clear();
    ui->b2LineEdit->clear();

    ui->reflLoDensityLineEdit->clear();
    ui->reflLoReadingLineEdit->clear();
    ui->reflHiDensityLineEdit->clear();
    ui->reflHiReadingLineEdit->clear();

    ui->tranLoDensityLineEdit->clear();
    ui->tranLoReadingLineEdit->clear();
    ui->tranHiDensityLineEdit->clear();
    ui->tranHiReadingLineEdit->clear();

    refreshButtonState();
}

void CalibrationBaselineTab::reloadAll()
{
    onCalGetAllValues();
}

void CalibrationBaselineTab::onConnectionOpened()
{
    // Clear the calibration page since values could have changed
    clear();
}

void CalibrationBaselineTab::onConnectionClosed()
{
    refreshButtonState();
}

void CalibrationBaselineTab::refreshButtonState()
{
    const QLocale locale = util::numberLocale();

    const bool connected = densInterface_->connected();
    if (connected) {
        ui->calGetAllPushButton->setEnabled(true);
        ui->lightGetPushButton->setEnabled(true);
        ui->gainCalPushButton->setEnabled(editable_);
        ui->gainGetPushButton->setEnabled(true);
        ui->slopeGetPushButton->setEnabled(true);
        ui->reflGetPushButton->setEnabled(true);
        ui->tranGetPushButton->setEnabled(true);

        // Populate read-only edit fields that are only set
        // via the protocol for consistency of the data formats
        if (ui->low0LineEdit->text().isEmpty()) {
            ui->low0LineEdit->setText(locale.toString(1));
        }
        if (ui->low1LineEdit->text().isEmpty()) {
            ui->low1LineEdit->setText(locale.toString(1));
        }
        if (ui->tranLoDensityLineEdit->text().isEmpty()) {
            ui->tranLoDensityLineEdit->setText(locale.toString(0.0F, 'f', 2));
        }

        ui->low0LineEdit->setEnabled(true);
        ui->low1LineEdit->setEnabled(true);
        ui->med0LineEdit->setEnabled(true);
        ui->med1LineEdit->setEnabled(true);
        ui->high0LineEdit->setEnabled(true);
        ui->high1LineEdit->setEnabled(true);
        ui->max0LineEdit->setEnabled(true);
        ui->max1LineEdit->setEnabled(true);

    } else {
        ui->calGetAllPushButton->setEnabled(false);
        ui->lightGetPushButton->setEnabled(false);
        ui->lightSetPushButton->setEnabled(false);
        ui->gainCalPushButton->setEnabled(false);
        ui->gainGetPushButton->setEnabled(false);
        ui->gainSetPushButton->setEnabled(false);
        ui->slopeGetPushButton->setEnabled(false);
        ui->slopeSetPushButton->setEnabled(false);
        ui->reflGetPushButton->setEnabled(false);
        ui->reflSetPushButton->setEnabled(false);
        ui->tranGetPushButton->setEnabled(false);
        ui->tranSetPushButton->setEnabled(false);
    }

    // Make calibration values editable only if connected
    ui->reflLightLineEdit->setReadOnly(!connected || !editable_);
    ui->tranLightLineEdit->setReadOnly(!connected || !editable_);

    ui->med0LineEdit->setReadOnly(!connected || !editable_);
    ui->med1LineEdit->setReadOnly(!connected || !editable_);
    ui->high0LineEdit->setReadOnly(!connected || !editable_);
    ui->high1LineEdit->setReadOnly(!connected || !editable_);
    ui->max0LineEdit->setReadOnly(!connected || !editable_);
    ui->max1LineEdit->setReadOnly(!connected || !editable_);

    ui->b0LineEdit->setReadOnly(!connected || !editable_);
    ui->b1LineEdit->setReadOnly(!connected || !editable_);
    ui->b2LineEdit->setReadOnly(!connected || !editable_);

    ui->reflLoDensityLineEdit->setReadOnly(!connected);
    ui->reflLoReadingLineEdit->setReadOnly(!connected);
    ui->reflHiDensityLineEdit->setReadOnly(!connected);
    ui->reflHiReadingLineEdit->setReadOnly(!connected);

    ui->tranLoReadingLineEdit->setReadOnly(!connected);
    ui->tranHiDensityLineEdit->setReadOnly(!connected);
    ui->tranHiReadingLineEdit->setReadOnly(!connected);
}

void CalibrationBaselineTab::onDensityReading(DensInterface::DensityType type, float dValue, float dZero, float rawValue, float corrValue)
{
    Q_UNUSED(dValue)
    Q_UNUSED(dZero)
    Q_UNUSED(rawValue)

    const QLocale locale = util::numberLocale();

    // Update calibration tab fields, if focused
    if (type == DensInterface::DensityReflection) {
        if (ui->reflLoReadingLineEdit->hasFocus()) {
            ui->reflLoReadingLineEdit->setText(locale.toString(corrValue, 'f'));
        } else if (ui->reflHiReadingLineEdit->hasFocus()) {
            ui->reflHiReadingLineEdit->setText(locale.toString(corrValue, 'f'));
        }
    } else {
        if (ui->tranLoReadingLineEdit->hasFocus()) {
            ui->tranLoReadingLineEdit->setText(locale.toString(corrValue, 'f'));
        } else if (ui->tranHiReadingLineEdit->hasFocus()) {
            ui->tranHiReadingLineEdit->setText(locale.toString(corrValue, 'f'));
        }
    }
}

void CalibrationBaselineTab::onCalGetAllValues()
{
    densInterface_->sendGetCalLight();
    densInterface_->sendGetCalGain();
    densInterface_->sendGetCalSlope();
    densInterface_->sendGetCalReflection();
    densInterface_->sendGetCalTransmission();
}

void CalibrationBaselineTab::onCalLightSetClicked()
{
    DensCalLight calLight;
    bool ok;

    calLight.setReflectionValue(ui->reflLightLineEdit->text().toInt(&ok));
    if (!ok) { return; }

    calLight.setTransmissionValue(ui->tranLightLineEdit->text().toInt(&ok));
    if (!ok) { return; }

    if (!calLight.isValid()) { return; }

    densInterface_->sendSetCalLight(calLight);
}

void CalibrationBaselineTab::onCalGainCalClicked()
{
    if (densInterface_->remoteControlEnabled()) {
        qWarning() << "Cannot start gain calibration while in remote mode";
        return;
    }
    ui->gainCalPushButton->setEnabled(false);

    QMessageBox messageBox;
    messageBox.setWindowTitle(tr("Sensor Gain Calibration"));
    messageBox.setText(tr("Hold the device firmly closed with no film in the optical path."));
    messageBox.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
    messageBox.setDefaultButton(QMessageBox::Ok);

    if (messageBox.exec() == QMessageBox::Ok) {
        GainCalibrationDialog dialog(densInterface_, this);
        dialog.exec();
        if (dialog.success()) {
            densInterface_->sendGetCalLight();
            densInterface_->sendGetCalGain();
        }
    }

    ui->gainCalPushButton->setEnabled(true);
}

void CalibrationBaselineTab::onCalGainSetClicked()
{
    DensCalGain calGain;
    bool ok;
    const QLocale locale = util::numberLocale();

    calGain.setLow0(1.0F);
    calGain.setLow1(1.0F);

    calGain.setMed0(locale.toFloat(ui->med0LineEdit->text(), &ok));
    if (!ok) { return; }

    calGain.setMed1(locale.toFloat(ui->med1LineEdit->text(), &ok));
    if (!ok) { return; }

    calGain.setHigh0(locale.toFloat(ui->high0LineEdit->text(), &ok));
    if (!ok) { return; }

    calGain.setHigh1(locale.toFloat(ui->high1LineEdit->text(), &ok));
    if (!ok) { return; }

    calGain.setMax0(locale.toFloat(ui->max0LineEdit->text(), &ok));
    if (!ok) { return; }

    calGain.setMax1(locale.toFloat(ui->max1LineEdit->text(), &ok));
    if (!ok) { return; }

    densInterface_->sendSetCalGain(calGain);
}

void CalibrationBaselineTab::onCalSlopeSetClicked()
{
    DensCalSlope calSlope;
    bool ok;
    const QLocale locale = util::numberLocale();

    calSlope.setB0(locale.toFloat(ui->b0LineEdit->text(), &ok));
    if (!ok) { return; }

    calSlope.setB1(locale.toFloat(ui->b1LineEdit->text(), &ok));
    if (!ok) { return; }

    calSlope.setB2(locale.toFloat(ui->b2LineEdit->text(), &ok));
    if (!ok) { return; }

    densInterface_->sendSetCalSlope(calSlope);
}

void CalibrationBaselineTab::onCalReflectionSetClicked()
{
    DensCalTarget calTarget;
    bool ok;
    const QLocale locale = util::numberLocale();

    calTarget.setLoDensity(locale.toFloat(ui->reflLoDensityLineEdit->text(), &ok));
    if (!ok) { return; }

    calTarget.setLoReading(locale.toFloat(ui->reflLoReadingLineEdit->text(), &ok));
    if (!ok) { return; }

    calTarget.setHiDensity(locale.toFloat(ui->reflHiDensityLineEdit->text(), &ok));
    if (!ok) { return; }

    calTarget.setHiReading(locale.toFloat(ui->reflHiReadingLineEdit->text(), &ok));
    if (!ok) { return; }

    densInterface_->sendSetCalReflection(calTarget);
}

void CalibrationBaselineTab::onCalTransmissionSetClicked()
{
    DensCalTarget calTarget;
    bool ok;
    const QLocale locale = util::numberLocale();

    calTarget.setLoDensity(0.0F);

    calTarget.setLoReading(locale.toFloat(ui->tranLoReadingLineEdit->text(), &ok));
    if (!ok) { return; }

    calTarget.setHiDensity(locale.toFloat(ui->tranHiDensityLineEdit->text(), &ok));
    if (!ok) { return; }

    calTarget.setHiReading(locale.toFloat(ui->tranHiReadingLineEdit->text(), &ok));
    if (!ok) { return; }

    densInterface_->sendSetCalTransmission(calTarget);
}

void CalibrationBaselineTab::onCalLightTextChanged()
{
    if (densInterface_->connected()
        && ui->reflLightLineEdit->hasAcceptableInput()
        && ui->tranLightLineEdit->hasAcceptableInput()) {
        ui->lightSetPushButton->setEnabled(editable_);
    } else {
        ui->lightSetPushButton->setEnabled(false);
    }

    const DensCalLight calLight = densInterface_->calLight();
    updateLineEditDirtyState(ui->reflLightLineEdit, calLight.reflectionValue());
    updateLineEditDirtyState(ui->tranLightLineEdit, calLight.transmissionValue());
}

void CalibrationBaselineTab::onCalGainTextChanged()
{
    if (densInterface_->connected()
        && !ui->low0LineEdit->text().isEmpty()
        && !ui->low1LineEdit->text().isEmpty()
        && ui->med0LineEdit->hasAcceptableInput()
        && ui->med1LineEdit->hasAcceptableInput()
        && ui->high0LineEdit->hasAcceptableInput()
        && ui->high1LineEdit->hasAcceptableInput()
        && ui->max0LineEdit->hasAcceptableInput()
        && ui->max1LineEdit->hasAcceptableInput()) {
        ui->gainSetPushButton->setEnabled(editable_);
    } else {
        ui->gainSetPushButton->setEnabled(false);
    }

    const DensCalGain calGain = densInterface_->calGain();
    updateLineEditDirtyState(ui->med0LineEdit, calGain.med0(), 6);
    updateLineEditDirtyState(ui->med1LineEdit, calGain.med1(), 6);
    updateLineEditDirtyState(ui->high0LineEdit, calGain.high0(), 6);
    updateLineEditDirtyState(ui->high1LineEdit, calGain.high1(), 6);
    updateLineEditDirtyState(ui->max0LineEdit, calGain.max0(), 6);
    updateLineEditDirtyState(ui->max1LineEdit, calGain.max1(), 6);
}

void CalibrationBaselineTab::onCalSlopeTextChanged()
{
    if (densInterface_->connected()
        && ui->b0LineEdit->hasAcceptableInput()
        && ui->b1LineEdit->hasAcceptableInput()
        && ui->b2LineEdit->hasAcceptableInput()) {
        ui->slopeSetPushButton->setEnabled(editable_);
    } else {
        ui->slopeSetPushButton->setEnabled(false);
    }

    const DensCalSlope calSlope = densInterface_->calSlope();
    updateLineEditDirtyState(ui->b0LineEdit, calSlope.b0(), 6);
    updateLineEditDirtyState(ui->b1LineEdit, calSlope.b1(), 6);
    updateLineEditDirtyState(ui->b2LineEdit, calSlope.b2(), 6);
}

void CalibrationBaselineTab::onCalReflectionTextChanged()
{
    if (densInterface_->connected()
        && ui->reflLoDensityLineEdit->hasAcceptableInput()
        && ui->reflLoReadingLineEdit->hasAcceptableInput()
        && ui->reflHiDensityLineEdit->hasAcceptableInput()
        && ui->reflHiReadingLineEdit->hasAcceptableInput()) {
        ui->reflSetPushButton->setEnabled(true);
    } else {
        ui->reflSetPushButton->setEnabled(false);
    }

    const DensCalTarget calTarget = densInterface_->calReflection();
    updateLineEditDirtyState(ui->reflLoDensityLineEdit, calTarget.loDensity(), densPrecision_);
    updateLineEditDirtyState(ui->reflLoReadingLineEdit, calTarget.loReading(), 6);
    updateLineEditDirtyState(ui->reflHiDensityLineEdit, calTarget.hiDensity(), densPrecision_);
    updateLineEditDirtyState(ui->reflHiReadingLineEdit, calTarget.hiReading(), 6);
}

void CalibrationBaselineTab::onCalTransmissionTextChanged()
{
    if (densInterface_->connected()
        && !ui->tranLoDensityLineEdit->text().isEmpty()
        && ui->tranLoReadingLineEdit->hasAcceptableInput()
        && ui->tranHiDensityLineEdit->hasAcceptableInput()
        && ui->tranHiReadingLineEdit->hasAcceptableInput()) {
        ui->tranSetPushButton->setEnabled(true);
    } else {
        ui->tranSetPushButton->setEnabled(false);
    }

    const DensCalTarget calTarget = densInterface_->calTransmission();
    updateLineEditDirtyState(ui->tranLoReadingLineEdit, calTarget.loReading(), 6);
    updateLineEditDirtyState(ui->tranHiDensityLineEdit, calTarget.hiDensity(), densPrecision_);
    updateLineEditDirtyState(ui->tranHiReadingLineEdit, calTarget.hiReading(), 6);
}

void CalibrationBaselineTab::onCalLightResponse()
{
    const DensCalLight calLight = densInterface_->calLight();

    ui->reflLightLineEdit->setText(QString::number(calLight.reflectionValue()));
    ui->tranLightLineEdit->setText(QString::number(calLight.transmissionValue()));

    onCalLightTextChanged();
}

void CalibrationBaselineTab::onCalGainResponse()
{
    const DensCalGain calGain = densInterface_->calGain();
    const QLocale locale = util::numberLocale();

    ui->low0LineEdit->setText(locale.toString(calGain.low0(), 'f'));
    ui->low1LineEdit->setText(locale.toString(calGain.low1(), 'f'));

    ui->med0LineEdit->setText(locale.toString(calGain.med0(), 'f'));
    ui->med1LineEdit->setText(locale.toString(calGain.med1(), 'f'));

    ui->high0LineEdit->setText(locale.toString(calGain.high0(), 'f'));
    ui->high1LineEdit->setText(locale.toString(calGain.high1(), 'f'));

    ui->max0LineEdit->setText(locale.toString(calGain.max0(), 'f'));
    ui->max1LineEdit->setText(locale.toString(calGain.max1(), 'f'));

    onCalGainTextChanged();
}

void CalibrationBaselineTab::onCalSlopeResponse()
{
    const DensCalSlope calSlope = densInterface_->calSlope();
    const QLocale locale = util::numberLocale();

    ui->b0LineEdit->setText(locale.toString(calSlope.b0(), 'f'));
    ui->b1LineEdit->setText(locale.toString(calSlope.b1(), 'f'));
    ui->b2LineEdit->setText(locale.toString(calSlope.b2(), 'f'));

    onCalSlopeTextChanged();
}

void CalibrationBaselineTab::onCalReflectionResponse()
{
    const DensCalTarget calReflection = densInterface_->calReflection();
    const QLocale locale = util::numberLocale();

    ui->reflLoDensityLineEdit->setText(locale.toString(calReflection.loDensity(), 'f', densPrecision_));
    ui->reflLoReadingLineEdit->setText(locale.toString(calReflection.loReading(), 'f', 6));
    ui->reflHiDensityLineEdit->setText(locale.toString(calReflection.hiDensity(), 'f', densPrecision_));
    ui->reflHiReadingLineEdit->setText(locale.toString(calReflection.hiReading(), 'f', 6));

    onCalReflectionTextChanged();
}

void CalibrationBaselineTab::onCalTransmissionResponse()
{
    const DensCalTarget calTransmission = densInterface_->calTransmission();
    const QLocale locale = util::numberLocale();

    ui->tranLoDensityLineEdit->setText(locale.toString(calTransmission.loDensity(), 'f', densPrecision_));
    ui->tranLoReadingLineEdit->setText(locale.toString(calTransmission.loReading(), 'f', 6));
    ui->tranHiDensityLineEdit->setText(locale.toString(calTransmission.hiDensity(), 'f', densPrecision_));
    ui->tranHiReadingLineEdit->setText(locale.toString(calTransmission.hiReading(), 'f', 6));

    onCalTransmissionTextChanged();
}

void CalibrationBaselineTab::onSlopeCalibrationTool()
{
    SlopeCalibrationDialog *dialog = new SlopeCalibrationDialog(densInterface_, this);
    connect(dialog, &QDialog::finished, this, &CalibrationBaselineTab::onSlopeCalibrationToolFinished);
    dialog->show();
}

void CalibrationBaselineTab::onSlopeCalibrationToolFinished(int result)
{
    SlopeCalibrationDialog *dialog = dynamic_cast<SlopeCalibrationDialog *>(sender());
    dialog->deleteLater();

    if (result == QDialog::Accepted) {
        const QLocale locale = util::numberLocale();
        auto result = dialog->calValues();
        ui->b0LineEdit->setText(locale.toString(std::get<0>(result), 'f'));
        ui->b1LineEdit->setText(locale.toString(std::get<1>(result), 'f'));
        ui->b2LineEdit->setText(locale.toString(std::get<2>(result), 'f'));
    }
}
