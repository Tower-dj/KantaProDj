#include "YouTubeSearchModel.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QUrlQuery>

YouTubeSearchModel::YouTubeSearchModel(QObject *parent) : QAbstractListModel(parent)
{
    QSettings settings;
    m_apiKey = settings.value("youtube/apiKey").toString();
}

int YouTubeSearchModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_results.size();
}

QVariant YouTubeSearchModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_results.size())
        return {};
    const auto &r = m_results.at(index.row());
    switch (role) {
    case VideoIdRole: return r.id;
    case TitleRole: return r.title;
    case ChannelRole: return r.channel;
    case ThumbnailRole: return r.thumbnail;
    default: return {};
    }
}

QHash<int, QByteArray> YouTubeSearchModel::roleNames() const
{
    return {{VideoIdRole, "videoId"}, {TitleRole, "title"},
            {ChannelRole, "channel"}, {ThumbnailRole, "thumbnail"}};
}

bool YouTubeSearchModel::searching() const { return m_searching; }
QString YouTubeSearchModel::error() const { return m_error; }
QString YouTubeSearchModel::apiKey() const { return m_apiKey; }

void YouTubeSearchModel::setApiKey(const QString &key)
{
    if (m_apiKey == key) return;
    m_apiKey = key.trimmed();
    QSettings settings;
    settings.setValue("youtube/apiKey", m_apiKey);
    emit apiKeyChanged();
}

void YouTubeSearchModel::search(const QString &query)
{
    if (m_apiKey.isEmpty()) {
        m_error = QStringLiteral("Inserisci la YouTube Data API key nelle impostazioni.");
        emit errorChanged();
        return;
    }
    if (query.trimmed().isEmpty()) return;
    if (m_reply) {
        m_reply->abort();
        m_reply->deleteLater();
        m_reply = nullptr;
    }

    QUrl url(QStringLiteral("https://www.googleapis.com/youtube/v3/search"));
    QUrlQuery params;
    params.addQueryItem("part", "snippet");
    params.addQueryItem("type", "video");
    params.addQueryItem("maxResults", "20");
    params.addQueryItem("videoEmbeddable", "true");
    params.addQueryItem("q", query.trimmed());
    params.addQueryItem("key", m_apiKey);
    url.setQuery(params);

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "KantaProDJ/0.2");
    m_reply = m_network.get(request);
    m_searching = true;
    m_error.clear();
    emit searchingChanged();
    emit errorChanged();
    connect(m_reply, &QNetworkReply::finished, this, &YouTubeSearchModel::handleReply);
}

void YouTubeSearchModel::handleReply()
{
    if (!m_reply) return;
    const auto reply = m_reply;
    m_reply = nullptr;
    const auto payload = reply->readAll();
    const auto networkError = reply->error();
    const auto networkMessage = reply->errorString();
    reply->deleteLater();

    m_searching = false;
    emit searchingChanged();

    if (networkError != QNetworkReply::NoError) {
        m_error = networkMessage;
        emit errorChanged();
        return;
    }

    const auto doc = QJsonDocument::fromJson(payload);
    const auto root = doc.object();
    if (root.contains("error")) {
        m_error = root.value("error").toObject().value("message").toString("YouTube API error");
        emit errorChanged();
        return;
    }

    QList<Result> next;
    const auto items = root.value("items").toArray();
    for (const auto &value : items) {
        const auto item = value.toObject();
        const auto id = item.value("id").toObject().value("videoId").toString();
        const auto snippet = item.value("snippet").toObject();
        if (id.isEmpty()) continue;
        const auto thumbs = snippet.value("thumbnails").toObject();
        auto thumb = thumbs.value("medium").toObject().value("url").toString();
        if (thumb.isEmpty())
            thumb = thumbs.value("default").toObject().value("url").toString();
        next.append({id, snippet.value("title").toString(),
                     snippet.value("channelTitle").toString(), thumb});
    }

    beginResetModel();
    m_results = next;
    endResetModel();
    m_error.clear();
    emit errorChanged();
}
