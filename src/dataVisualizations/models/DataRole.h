
// DataRole
// Lightweight binding of a column name with a change notification hook.
#pragma once
#include <memory>
#include <string>

#include "AbstractModel.h"

class DataRole : public AbstractModel {
  public:
    DataRole() = default;
    const char *modelType() const noexcept override { return "DataRole"; }
    void setColumnName(const std::string &columnName) {
        this->columnName = columnName;
        // Fire a detailed change event for bubbling chains via AbstractModel.
        notifyPropertyChanged("name");
    }
    const std::string &getColumnName() const { return columnName; }

  private:
    std::string columnName;
};
