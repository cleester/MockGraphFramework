#include "ColumnData.h"

#include <memory>

#include "NumericRange.h"
#include "StringRange.h"

// Constructors capture ownership of provided vectors and set the active type.
ColumnData::ColumnData() : type_(DataType::Invalid) {}

ColumnData::ColumnData(std::vector<std::string> strings) : type_(DataType::String), strings_(std::move(strings)) {}

ColumnData::ColumnData(std::vector<double> numbers) : type_(DataType::Numeric), numbers_(std::move(numbers)) {}

// Type/query helpers.
ColumnData::DataType ColumnData::type() const { return type_; }

bool ColumnData::isInvalid() const { return type_ == DataType::Invalid; }

bool ColumnData::isString() const { return type_ == DataType::String; }

bool ColumnData::isNumeric() const { return type_ == DataType::Numeric; }

// Size reflects the active storage.
size_t ColumnData::size() const {
    if (isString())
        return strings_.size();
    if (isNumeric())
        return numbers_.size();
    return 0;
}

// Accessors enforce type safety via exceptions.
const std::vector<std::string> &ColumnData::asStrings() const {
    if (!isString())
        throw std::logic_error("ColumnData: not string");
    return strings_;
}

const std::vector<double> &ColumnData::asNumbers() const {
    if (!isNumeric())
        throw std::logic_error("ColumnData: not numeric");
    return numbers_;
}

// Build a concrete range capturing the distribution of this column.
// Returns nullptr for Invalid or empty columns.
std::unique_ptr<AbstractRange> ColumnData::getRange() const {
    if (size() == 0)
        return nullptr;
    if (isString()) {
        auto range = std::make_unique<StringRange>();
        range->mergeRange(*this);
        return range;
    }
    if (isNumeric()) {
        auto range = std::make_unique<NumericRange>();
        range->mergeRange(*this);
        return range;
    }
    return nullptr;
}
