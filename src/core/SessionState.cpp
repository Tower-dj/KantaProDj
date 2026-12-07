#include "SessionState.h"

SessionState::SessionState(QObject *parent) : QObject(parent) {}
QString SessionState::projectName() const { return QStringLiteral("KantaProDJ"); }
QString SessionState::masterStatus() const { return m_masterStatus; }
