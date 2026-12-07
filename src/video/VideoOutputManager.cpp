#include "VideoOutputManager.h"
#include <QGuiApplication>
#include <QScreen>

VideoOutputManager::VideoOutputManager(QObject *parent) : QObject(parent)
{
    refreshDisplays();
}

QStringList VideoOutputManager::displays() const { return m_displays; }

void VideoOutputManager::refreshDisplays()
{
    m_displays.clear();
    const auto screens = QGuiApplication::screens();
    for (int i = 0; i < screens.size(); ++i) {
        const auto *screen = screens.at(i);
        m_displays << QStringLiteral("%1 — %2x%3")
            .arg(screen->name())
            .arg(screen->size().width())
            .arg(screen->size().height());
    }
    emit displaysChanged();
}

void VideoOutputManager::setProgramDisplay(int index)
{
    if (index >= 0 && index < m_displays.size())
        emit programDisplayChanged(index);
}
