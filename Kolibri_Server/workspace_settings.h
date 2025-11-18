#ifndef WORKSPACE_SETTINGS_H
#define WORKSPACE_SETTINGS_H

#include <QWidget>
#include <vector>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QIntValidator>
#include <QDoubleValidator>

class WorkSpace_Settings : public QWidget
{
    Q_OBJECT
public:
    explicit WorkSpace_Settings(QWidget *parent = nullptr);
private:
    std::vector<int> m_Connections;              //список идентификаторов подключений клиентов к серверу
    QString m_StoredBandWidth;                   //текущее установленное значение band width
    QString m_StoredLostPackets;                 //текущее установленное значение lost packets
    QString m_StoredCpuUsage;                    //текущее установленное значение CPU usage
    QString m_StoredMemoryUsage;                 //текущее установленное значение memory usage

    QLabel* m_LabelBandWidth; QLineEdit* m_EditBandWidth;            //поле ввода band width
    QLabel* m_LabelLostPackets; QLineEdit* m_EditLostPackets;        //поле ввода lost packets
    QLabel* m_LabelCpuUsage; QLineEdit* m_EditCpuUsage;              //поле ввода CPU usage
    QLabel* m_LabelMemoryUsage; QLineEdit* m_EditMemoryUsage;        //поле ввода memory usage
    QPushButton* m_ButtonSave;                   //кнопка применения изменений

    /*Изменение цвета текста у заданной надписи*/
    void setLabelTextColor(QLabel* ALabel, Qt::GlobalColor AColor);
    /*Проверка корректности ввода в поле*/
    bool validateField(QLineEdit* AField, QLabel* InvalidIndicator);
protected:
    void showEvent(QShowEvent *Event) override;
private slots:
    /*Обработчик изменения поля ввода band width*/
    void onBandWidthChanged(const QString& FieldText);
    /*Обработчик изменения поля ввода lost packets*/
    void onLostPacketsChanged(const QString& FieldText);
    /*Обработчик изменения поля ввода CPU usage*/
    void onCpuUsageChanged(const QString& FieldText);
    /*Обработчик изменения поля ввода memory usage*/
    void onMemoryUsageChanged(const QString& FieldText);
    /*Обработчик нажатия кнопки сохранения*/
    void onSaveClicked();
public:
    /*Чтение значений установленных пользователем параметров*/
    QVariantMap storedSettings() const;
signals:
    /*Извещение об изменении настроек*/
    void settingsApplied();
};

#endif // WORKSPACE_SETTINGS_H
