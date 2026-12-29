#pragma once
#include "GraphModel.h"

namespace CALUMI::Motion
{
    class NodeGroupListProxy : public QAbstractItemModel
    {
        Q_OBJECT
        QML_ELEMENT
        Q_PROPERTY(GraphModel* sourceModel READ sourceModel WRITE setSourceModel NOTIFY sourceModelChanged)
        Q_PROPERTY(QUuid targetNodeId READ targetNodeId WRITE setTargetNodeId NOTIFY targetNodeIdChanged)
    public:
        explicit NodeGroupListProxy(QObject *parent = nullptr) : QAbstractItemModel(parent) {}
        ~NodeGroupListProxy() override = default;

        enum class Role
        {
            GroupTitle = Qt::UserRole + 1,
            GroupColor,
            IsGroup,
            NodeId,
        };

    private:
        static constexpr quintptr InternalGroupId = 0;
        static bool isGroupIndex(const QModelIndex &idx);
        static int groupRowForChild(const QModelIndex &child);

    public:

        [[nodiscard]] QHash<int, QByteArray> roleNames() const override;

        [[nodiscard]] int rowCount(const QModelIndex& parent) const override;
        [[nodiscard]] int columnCount(const QModelIndex& parent) const override;

        [[nodiscard]] QModelIndex parent(const QModelIndex &child) const override;
        [[nodiscard]] QModelIndex index(int row, int column, const QModelIndex& parent) const override;

        [[nodiscard]] QVariant data(const QModelIndex& index, int role) const override;
        bool setData(const QModelIndex& index, const QVariant& value, int role) override;

        void setSourceModel(GraphModel* model);
        void setTargetNodeId(QUuid targetNodeId = {});

        [[nodiscard]] GraphModel* sourceModel() const;
        [[nodiscard]] QUuid targetNodeId() const;

    public slots:
        void resetSourceModel();

    signals:
        void sourceModelChanged();
        void targetNodeIdChanged();

    private:
        QPointer<GraphModel> m_model;
        QUuid m_targetNodeId = {};
    };
}
