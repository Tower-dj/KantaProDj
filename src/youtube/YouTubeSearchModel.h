#pragma once
#include <QAbstractListModel>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QSettings>

class YouTubeSearchModel final : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(bool searching READ searching NOTIFY searchingChanged)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)
    Q_PROPERTY(QString apiKey READ apiKey WRITE setApiKey NOTIFY apiKeyChanged)
public:
    enum Roles { VideoIdRole = Qt::UserRole + 1, TitleRole, ChannelRole, ThumbnailRole };
    explicit YouTubeSearchModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

    bool searching() const;
    QString error() const;
    QString apiKey() const;
    void setApiKey(const QString &key);

    Q_INVOKABLE void search(const QString &query);

signals:
    void searchingChanged();
    void errorChanged();
    void apiKeyChanged();

private slots:
    void handleReply();

private:
    struct Result { QString id, title, channel, thumbnail; };
    QNetworkAccessManager m_network;
    QList<Result> m_results;
    QNetworkReply *m_reply = nullptr;
    QString m_apiKey;
    QString m_error;
    bool m_searching = false;
};
