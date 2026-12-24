#include <stdio.h>
#include <stdlib.h>
#include "dag.h"
#include "yaml_parser.h"
#include "dag_check.h"
#include "scheduler.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <dag.yaml>\n", argv[0]);
        return 1;
    }

    DAG dag;
    if (parse_yaml(argv[1], &dag) != 0) {
        fprintf(stderr, "Ошибка парсинга YAML\n");
        return 1;
    }

    if (dag_validate(&dag) != 0) {
        fprintf(stderr, "DAG не прошёл проверку\n");
        return 1;
    }

    printf("DAG корректен: %d джоб\n", dag.job_count);
    return run_dag(&dag) == 0 ? 0 : 1;
}
