#pragma once
#include <QAbstractItemModel>

#include "GraphModel.h"

namespace CALUMI::Motion
{
    class GraphTreeModel : public QAbstractItemModel
    {
        Q_OBJECT
    public:
        explicit GraphTreeModel(GraphModel* model, QObject *parent = nullptr);

    private:
        QPointer<GraphModel> m_model;
    };
}
