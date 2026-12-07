#pragma once
#include <QObject>
#include <QStringList>

class VideoOutputManager final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QStringList displays READ displays NOTIFY displaysChanged)
public:
    explicit VideoOutputManager(QObject *parent = nullptr);
    QStringList displays() const;
    Q_INVOKABLE void refreshDisplays();
    Q_INVOKABLE void setProgramDisplay(int index);

signals:
    void displaysChanged();
    void programDisplayChanged(int index);

private:
    QStringList m_displays;
};
