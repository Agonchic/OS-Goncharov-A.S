#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
make
check() {
    input=$1
    expected_status=$2
    expected_order=$3
    expected_message=$4
    printf '\n$ ./dag_scheduler %s\n' "$input"
    status=0
    output=$(./dag_scheduler "$input" 2>&1) || status=$?
    printf '%s\n' "$output"
    order=$(printf '%s\n' "$output" | awk '/^\[start\]/{s=s "+" $3} /^\[done\]/{s=s "=" $3} /^\[fail\]/{s=s "!" $3} END{print s}')
    if [ "$status" != "$expected_status" ] || [ "$order" != "$expected_order" ] ||
       ! printf '%s\n' "$output" | grep -Fq "$expected_message"; then
        printf 'Ошибка теста %s, код %s, порядок %s\n' "$input" "$status" "$order" >&2
        exit 1
    fi
    printf 'OK (код %d)\n' "$status"
}
check dag.yaml 0 '+1=1+2=2+3=3+4=4+5=5+6=6' '[done]  job 6'
check tests/cycle.yaml 1 '' 'обнаружен цикл'
check tests/disconnected.yaml 1 '' 'граф не связный (джоба 3)'
check tests/no_finish.yaml 1 '' 'обнаружен цикл'
check tests/failure.yaml 1 '+1=1+2=2+3!3' '[fail]  job 3'
check tests/unknown.yaml 1 '' 'неизвестный id в deps'
check tests/reordered.yaml 0 '+3=3+5=5+2=2+1=1+4=4+6=6' '[done]  job 6'
printf '\nВсе 7 тестов пройдены.\n'
