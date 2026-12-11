run_benchmark() {
    local name=$1
    local repo_dir results_dir output_dir width height entities ticks seed repeat latency

    repo_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
    results_dir="$repo_dir/benchmark-results"
    mkdir -p "$results_dir"
    output_dir=$(mktemp -d "$results_dir/$name.XXXXXX")

    make -C "$repo_dir" sim </dev/null

    {
        printf 'width,height,entities,ticks,seed,repeat,latency_ms\n'
        while read -r width height entities ticks; do
            for seed in 123 456 2026; do
                for ((repeat = 1; repeat <= 5; ++repeat)); do
                    latency=$("$repo_dir/sim" /dev/null "$entities" "$width" "$height" "$ticks" off "$seed")
                    printf '%s,%s,%s,%s,%s,%s,%s\n' "$width" "$height" "$entities" "$ticks" "$seed" "$repeat" "$latency"
                done
            done
        done
    } > "$output_dir/trials.csv"
    printf 'Results written to %s\n' "$output_dir/trials.csv"
}
