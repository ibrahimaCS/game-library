// headers/MediaItem.h
#ifndef MEDIAITEM_H
#define MEDIAITEM_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QDateTime>
#include <QJsonObject>

/**
 * @file MediaItem.h
 * @brief Abstract base for every item shown in the library tree.
 * @author Ibrahima DIABY
 */

/**
 * @class MediaItem
 * @brief Common interface for Platform and Game.
 *
 * Carries shared attributes (title, tags, add date) and the virtual
 * contract every child must honour: toJson() for persistence and a
 * static factory fromJson() for polymorphic loading.
 */
class MediaItem : public QObject
{
    Q_OBJECT
public:
    explicit MediaItem(const QString& titre, QObject* parent = nullptr);
    ~MediaItem() override = default;

    const QString& titre() const {
        return m_titre;
    }
    const QStringList& tags() const {
        return m_tags;
    }
    QDateTime dateAjout() const {
        return m_dateAjout;
    }

    /// Polymorphic serialisation. Each subclass writes its own shape.
    virtual QJsonObject toJson() const = 0;

    /// Factory dispatching on obj["type"] -> Platform or Game.
    static MediaItem* fromJson(const QJsonObject& obj);

public slots:
    void setTitre(const QString& titre);
    void ajouterTag(const QString& tag);
    void retirerTag(const QString& tag);

signals:
    void titreChange(const QString& nouveauTitre);
    void tagsChanges();

protected:
    QString m_titre;
    QStringList m_tags;
    QDateTime m_dateAjout;
};

#endif

