#pragma once
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "ColumnData.h"

class DataRole;

/*

  DataSet is a named collection of homogeneous columns (ColumnData) with a shared row count.
  - All columns must have the same number of rows; addColumn enforces this invariant.
  - Column names must be unique; adding a duplicate name throws std::invalid_argument.
  - getColumn(name) returns a reference; if the name is unknown or empty, a static Invalid column is returned.
    This allows call sites to query isInvalid() instead of handling exceptions for missing columns.
  - getRowCount() reflects the enforced row count across all columns; 0 for an empty dataset.
  - Thread-safety: not synchronized; concurrent writes are unsafe. Concurrent reads are safe after construction.

*/
class DataSet {
  public:
    // Add a column under a unique name. Enforces shared row count across the dataset.
    void addColumn(const std::string &columnName, ColumnData data);

    // Convenience overloads to construct ColumnData in place via move.
    void addColumn(const std::string &columnName, std::vector<std::string> strings);
    void addColumn(const std::string &columnName, std::vector<double> numbers);

    // Lookup by name or DataRole; missing names return a static Invalid column reference.
    const ColumnData &getColumn(const std::string &columnName) const;
    const ColumnData &getColumn(const DataRole &role) const;

    // Number of rows in the dataset (0 if no columns).
    size_t getRowCount() const;

    // Whether a column exists.
    bool hasColumn(const std::string &name) const;

  private:
    std::unordered_map<std::string, ColumnData> columns;
    size_t rowCount = 0;
};
