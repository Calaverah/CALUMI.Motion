#pragma once
#include <QAbstractItemModel>

#include "GraphModel.h"

namespace CALUMI::Motion
{
    class GraphTreeProxy : public QAbstractItemModel
    {
        Q_OBJECT
        QML_ELEMENT
        Q_PROPERTY(GraphModel* sourceModel READ sourceModel WRITE setSourceModel NOTIFY sourceModelChanged)
    public:
        explicit GraphTreeProxy(QObject* parent = Q_NULLPTR);

        [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

        [[nodiscard]] int rowCount(const QModelIndex& parent) const override;
        [[nodiscard]] int columnCount(const QModelIndex& parent) const override;

        [[nodiscard]] QModelIndex index(int row, int column, const QModelIndex& parent) const override;
        [[nodiscard]] QModelIndex index(QUuid nodeId) const;
        [[nodiscard]] QModelIndex parent(const QModelIndex& child) const override;

        [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
        bool setData(const QModelIndex& index, const QVariant& value, int role) override;

        void setSourceModel(GraphModel* model);
        [[nodiscard]] GraphModel* sourceModel() const;

    public slots:
        void resetSourceModel();

    signals:
        void sourceModelChanged();

    private:
        QPointer<GraphModel> m_model;
    };
}
