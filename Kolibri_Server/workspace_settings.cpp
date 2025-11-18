#include "workspace_settings.h"
#include "supportedsettings.h"

WorkSpace_Settings::WorkSpace_Settings(QWidget *parent) :
    QWidget{parent},
    m_StoredBandWidth{""},
    m_StoredLostPackets{""},
    m_StoredCpuUsage{""},
    m_StoredMemoryUsage{""}
{
    /*Настраиваем части виджета*/
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QGridLayout* dataLayout = new QGridLayout();           //часть ввода данных
    QHBoxLayout* buttonLayout = new QHBoxLayout();         //часть кнопок
    mainLayout->addLayout(dataLayout);
    mainLayout->addLayout(buttonLayout);
    mainLayout->insertStretch(-1);
    /*Настраиваем часть ввода данных*/
    m_LabelBandWidth = new QLabel(tr("Minimum band width value") + ":");
    m_EditBandWidth = new QLineEdit();
    m_EditBandWidth->setValidator(new QIntValidator(0, 100, this));
    m_LabelLostPackets = new QLabel(tr("Maximum lost packets value") + ":");
    m_EditLostPackets = new QLineEdit();
    m_EditLostPackets->setValidator(new QDoubleValidator(0.0, 100.0, 2, this));
    m_LabelCpuUsage = new QLabel(tr("Maximum CPU usage value") + ":");
    m_EditCpuUsage = new QLineEdit();
    m_EditCpuUsage->setValidator(new QIntValidator(0, 100, this));
    m_LabelMemoryUsage = new QLabel(tr("Maximum memory usage value") + ":");
    m_EditMemoryUsage = new QLineEdit();
    m_EditMemoryUsage->setValidator(new QIntValidator(0, 100, this));
    dataLayout->addWidget(m_LabelBandWidth, 0, 0);
    dataLayout->addWidget(m_EditBandWidth, 0, 1);
    dataLayout->addWidget(m_LabelLostPackets, 1, 0);
    dataLayout->addWidget(m_EditLostPackets, 1, 1);
    dataLayout->addWidget(m_LabelCpuUsage, 2, 0);
    dataLayout->addWidget(m_EditCpuUsage, 2, 1);
    dataLayout->addWidget(m_LabelMemoryUsage, 3, 0);
    dataLayout->addWidget(m_EditMemoryUsage, 3, 1);
    /*Настраиваем часть кнопок*/
    m_ButtonSave = new QPushButton(tr("OK"));
    buttonLayout->addWidget(m_ButtonSave);
    buttonLayout->insertStretch(0);
    /*Настраиваем поведение виджета*/
    connect(m_EditBandWidth, SIGNAL(textChanged(QString)), this, SLOT(onBandWidthChanged(QString)));
    connect(m_EditLostPackets, SIGNAL(textChanged(QString)), this, SLOT(onLostPacketsChanged(QString)));
    connect(m_EditCpuUsage, SIGNAL(textChanged(QString)), this, SLOT(onCpuUsageChanged(QString)));
    connect(m_EditMemoryUsage, SIGNAL(textChanged(QString)), this, SLOT(onMemoryUsageChanged(QString)));
    connect(m_ButtonSave, SIGNAL(clicked(bool)), this, SLOT(onSaveClicked()));
}

/*Изменение цвета текста у заданной надписи*/
void WorkSpace_Settings::setLabelTextColor(QLabel* ALabel, Qt::GlobalColor AColor)
{
    QPalette palette = ALabel->palette();
    palette.setColor(ALabel->foregroundRole(), AColor);
    ALabel->setPalette(palette);
}

/*Проверка корректности ввода в поле*/
bool WorkSpace_Settings::validateField(QLineEdit* AField, QLabel* InvalidIndicator)
{
    if (AField->text().isEmpty() || (AField->validator() == nullptr)) return true;
    QString data = AField->text();
    int pos = 0;
    bool result = (AField->validator()->validate(data, pos) == QValidator::Acceptable);
    if (!result) setLabelTextColor(InvalidIndicator, Qt::GlobalColor::red);
    return result;
}

void WorkSpace_Settings::showEvent(QShowEvent *Event)
{
    m_EditBandWidth->setText(m_StoredBandWidth);
    m_EditLostPackets->setText(m_StoredLostPackets);
    m_EditCpuUsage->setText(m_StoredCpuUsage);
    m_EditMemoryUsage->setText(m_StoredMemoryUsage);
}

/*Обработчик изменения поля ввода band width*/
void WorkSpace_Settings::onBandWidthChanged(const QString& FieldText)
{
    (void)FieldText;
    setLabelTextColor(m_LabelBandWidth, Qt::GlobalColor::black);
}

/*Обработчик изменения поля ввода lost packets*/
void WorkSpace_Settings::onLostPacketsChanged(const QString& FieldText)
{
    (void)FieldText;
    setLabelTextColor(m_LabelLostPackets, Qt::GlobalColor::black);
}

/*Обработчик изменения поля ввода CPU usage*/
void WorkSpace_Settings::onCpuUsageChanged(const QString& FieldText)
{
    (void)FieldText;
    setLabelTextColor(m_LabelCpuUsage, Qt::GlobalColor::black);
}

/*Обработчик изменения поля ввода memory usage*/
void WorkSpace_Settings::onMemoryUsageChanged(const QString& FieldText)
{
    (void)FieldText;
    setLabelTextColor(m_LabelMemoryUsage, Qt::GlobalColor::black);
}

/*Обработчик нажатия кнопки сохранения*/
void WorkSpace_Settings::onSaveClicked()
{
    bool bw = validateField(m_EditBandWidth, m_LabelBandWidth);
    bool lp = validateField(m_EditLostPackets, m_LabelLostPackets);
    bool cu = validateField(m_EditCpuUsage, m_LabelCpuUsage);
    bool mu = validateField(m_EditMemoryUsage, m_LabelMemoryUsage);
    if (bw && lp && cu && mu) {
        m_StoredBandWidth = m_EditBandWidth->text();
        m_StoredLostPackets = m_EditLostPackets->text();
        m_StoredCpuUsage = m_EditCpuUsage->text();
        m_StoredMemoryUsage = m_EditMemoryUsage->text();
        emit settingsApplied();
    }
}

/*Чтение значений установленных пользователем параметров*/
QVariantMap WorkSpace_Settings::storedSettings() const
{
    QVariantMap result;
    result[settings::band_width] = QVariant((m_StoredBandWidth == "") ? -1 : m_StoredBandWidth.toInt());
    result[settings::lost_packets] = QVariant((m_StoredLostPackets == "") ? -1.0 : m_StoredLostPackets.toDouble());
    result[settings::cpu_usage] = QVariant((m_StoredCpuUsage == "") ? -1 : m_StoredCpuUsage.toInt());
    result[settings::memory_usage] = QVariant((m_StoredMemoryUsage == "") ? -1 : m_StoredMemoryUsage.toInt());
    return result;
}
