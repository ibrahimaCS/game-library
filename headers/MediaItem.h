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
 * @brief Base class for Platform and Game.
 * Groups the three shared fields (title, tags, release date) and the
 * polymorphic persistence contract: a virtual toJson() each subclass
 * writes itself, and a static fromJson() that acts as factory when
 * loading.
 */
class MediaItem : public QObject
{
    Q_OBJECT
public:
    /**
     * @brief Build a MediaItem with its title, release date and tags.
     * @param titre  Display name used in the tree view.
     * @param dateAjout Release date; leave empty if unknown at build time.
     * @param tags  Optional initial tag list.
     * @param parent  Qt parent for ownership.
     */
    explicit MediaItem(const QString& titre,
                        const QDateTime& dateAjout = {},
                        const QStringList& tags = {},
                        QObject* parent = nullptr);
    
    MediaItem(const QString& titre, QObject* parent)
            : MediaItem(titre, QDateTime(), QStringList(), parent) {}
    ~MediaItem() override = default;

    // Title shown in the view.
    const QString& titre() const {
        return m_titre;
    }

    // Free-form tags attached to the item.
    const QStringList& tags() const {
        return m_tags;
    }

    // Release date of the item.
    QDateTime dateAjout() const {
        return m_dateAjout;
    }

    // Set the release date (typically called from fromJson() during load).
    void setDateAjout(const QDateTime& d) {
        m_dateAjout = d;
    }

    /**
     * @brief Serialise the item to JSON.
     * Virtual so every subclass writes its own shape and its own children
     */
    virtual QJsonObject toJson() const = 0;

    /**
     * @brief Factory method dispatching on obj["type"].
     * @param obj JSON object previously written by toJson().
     * @return A new Platform or Game, or nullptr if the
     *      "type" field is missing or unknown.
     */
    static MediaItem* fromJson(const QJsonObject& obj);


public slots:
    // Update the title; emits titreChange() only if the value really changed.
    void setTitre(const QString& titre);

    // Append a tag (no-op if empty or already present).
    void ajouterTag(const QString& tag);

    // Remove the first occurrence of @p tag (no-op if absent).
    void retirerTag(const QString& tag);


signals:
    // Emitted after the title has changed.
    void titreChange(const QString& nouveauTitre);

    // Emitted after the tag list was modified (add or remove).
    void tagsChanges();

protected:
    QString m_titre;
    QStringList m_tags;
    QDateTime m_dateAjout;
};

#endif
