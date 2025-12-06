#pragma once
#include <string>
#include <vector>
#include <map>
#include <sstream>

class SqlSelectQueryBuilder {
public:

    SqlSelectQueryBuilder& AddColumn(const std::string& column) {
        columns_.push_back(column);
        return *this;
    }

    SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept {
        columns_.insert(columns_.end(), columns.begin(), columns.end());
        return *this;
    }

    SqlSelectQueryBuilder& AddFrom(const std::string& table) {
        from_ = table;
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::string& column,
        const std::string& value) {
        where_conditions_[column] = value;
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept {
        for (const auto& [key, value] : kv) {
            where_conditions_[key] = value;
        }
        return *this;
    }

    // Построение запроса
    std::string BuildQuery() const {
        std::ostringstream query;

        query << "SELECT ";
        if (columns_.empty()) {
            query << "*";
        }
        else {
            for (size_t i = 0; i < columns_.size(); ++i) {
                query << columns_[i];
                if (i + 1 < columns_.size())
                    query << ", ";
            }
        }

        if (!from_.empty()) {
            query << " FROM " << from_;
        }

        if (!where_conditions_.empty()) {
            query << " WHERE ";
            bool first = true;
            for (const auto& [col, val] : where_conditions_) {
                if (!first) query << " AND ";
                query << col << "=" << val;
                first = false;
            }
        }

        query << ";";
        return query.str();
    }

private:
    std::vector<std::string> columns_;
    std::string from_;
    std::map<std::string, std::string> where_conditions_;
};
