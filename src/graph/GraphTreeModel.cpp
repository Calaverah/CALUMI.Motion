#include "GraphTreeModel.h"

namespace CALUMI::Motion
{
    GraphTreeModel::GraphTreeModel(GraphModel* model, QObject* parent) : QAbstractItemModel(parent), m_model(model)
    {

    }
}
