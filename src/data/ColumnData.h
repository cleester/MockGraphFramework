#pragma once
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

class AbstractRange;
class StringRange;
class NumericRange;
class NumericAsStringRange;

/*

  ColumnData represents a single, homogeneously typed column of values.
  - Supported types are string and numeric (double). An Invalid state represents an empty/missing column.
  - Accessors are type-safe: calling asStrings/asNumbers on the wrong type throws std::logic_error.
  - size() returns the number of elements for valid types; 0 for Invalid.
  - getRange() computes and returns a concrete AbstractRange:
      * String columns -> StringRange accumulating unique values
      * Numeric columns -> NumericRange tracking min/max (NaN/inf are ignored upstream by range impls)
      * Empty columns -> nullptr
  - Instances are movable; copying may be expensive for large columns, prefer move where possible.
  - Thread-safety: read-only operations are safe to call concurrently on a const instance; mutation occurs
    only during construction and is not synchronized.

*/
class ColumnData {
  public:
    enum class DataType { Invalid, String, Numeric };

    // Construct an Invalid (empty) column.
    ColumnData();

    // Construct a String column by taking ownership of the provided vector.
    ColumnData(std::vector<std::string> strings);

    // Construct a Numeric column by taking ownership of the provided vector.
    ColumnData(std::vector<double> numbers);

    // Returns the underlying data type.
    DataType type() const;

    // Convenience type checks.
    bool isInvalid() const;
    bool isString() const;
    bool isNumeric() const;

    // Number of elements; 0 if Invalid.
    size_t size() const;

    // Access the underlying storage. Throws std::logic_error if the type does not match.
    const std::vector<std::string> &asStrings() const;
    const std::vector<double> &asNumbers() const;

    // Build a range object describing the data. Returns nullptr for Invalid or empty columns.
    std::unique_ptr<AbstractRange> getRange() const;

  private:
    DataType type_;
    std::vector<std::string> strings_;
    std::vector<double> numbers_;
};
