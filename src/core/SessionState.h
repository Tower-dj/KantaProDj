#pragma once
#include <QObject>
#include <QString>

class SessionState final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString projectName READ projectName CONSTANT)
    Q_PROPERTY(QString masterStatus READ masterStatus NOTIFY masterStatusChanged)
public:
    explicit SessionState(QObject *parent = nullptr);
    QString projectName() const;
    QString masterStatus() const;

signals:
    void masterStatusChanged();

private:
    QString m_masterStatus = QStringLiteral("ENGINE OFFLINE — prototype");
};
