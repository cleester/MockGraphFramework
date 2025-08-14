#include "DataSet.h"

#include <stdexcept>

#include "DataRole.h"

// Adds a column after enforcing uniqueness and shared row count invariants.
void DataSet::addColumn(const std::string &columnName, ColumnData data) {
    if (columns.count(columnName))
        throw std::invalid_argument("Column '" + columnName + "' already exists.");
    if (!columns.empty() && data.size() != rowCount)
        throw std::invalid_argument("All columns must have same row count.");
    rowCount = data.size();
    columns.emplace(columnName, std::move(data));
}

// Convenience overloads construct and forward.
void DataSet::addColumn(const std::string &columnName, std::vector<std::string> strings) { addColumn(columnName, ColumnData(std::move(strings))); }

void DataSet::addColumn(const std::string &columnName, std::vector<double> numbers) { addColumn(columnName, ColumnData(std::move(numbers))); }

// Look up a column by name. Returns a static Invalid column when not found or name is empty.
const ColumnData &DataSet::getColumn(const std::string &columnName) const {
    if (columnName.empty()) {
        static const ColumnData invalidColumn;
        return invalidColumn;
    }
    auto columnIt = columns.find(columnName);
    if (columnIt == columns.end()) {
        static const ColumnData invalidColumn;
        return invalidColumn;
    }
    return columnIt->second;
}

// Role-based lookup delegates to name-based resolution.
const ColumnData &DataSet::getColumn(const DataRole &role) const { return getColumn(role.getColumnName()); }

// Simple accessors.
size_t DataSet::getRowCount() const { return rowCount; }

bool DataSet::hasColumn(const std::string &name) const { return columns.count(name) > 0; }
