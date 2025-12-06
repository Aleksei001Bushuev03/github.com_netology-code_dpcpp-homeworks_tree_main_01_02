#include <iostream>
#include "sql_query_builder.h"

int main() {
    SqlSelectQueryBuilder builder;

    builder.AddColumns({ "name", "age", "salary" })
        .AddFrom("employees")
        .AddWhere({ {"age", "30"}, {"salary", "5000"} });

    std::cout << builder.BuildQuery() << std::endl;

    return 0;
}
