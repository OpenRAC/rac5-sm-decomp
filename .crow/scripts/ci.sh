#!/usr/bin/env bash
# The jobs of Crow CI (.crow/*.yaml), one per workflow:
#
#   .crow/scripts/ci.sh checks     tests, the tables' and docs' checks, no game data
#   .crow/scripts/ci.sh progress   the committed progress reports are current and valid
#   .crow/scripts/ci.sh publish    progress, then the reports go to the progress branch
#   .crow/scripts/ci.sh build      the agent's discs against the committed tables (none: it fails)
#
# A pull request is checked as it will land: merged into its target. Every job takes its tools
# from pixi (lib.sh).
set -euo pipefail

job=${1:?usage: ci.sh checks|progress|publish|build}

# --- this repository ---

ci_name=rac5-sm-decomp
base_branch=master

# shellcheck source=.crow/scripts/lib.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib.sh"

# The versions (tools/versions.py). us is the primary.
versions=(us pal)
# Each version's disc image on the agent and its SHA-256 (tools/versions.py).
declare -A discs=(
    [us]="rac5-ntsc.iso ceae10a40d916eb78134c21cfe3d939a5c5d0a682a9382e1586df3274be7c7dc"
    [pal]="rac5-pal.iso d8826c4aef806d0a337c0b2fbcbf01e75efda2e410a07534200509bceda16131"
)

# --- checks ---

job_checks() {
    say "Synthetic ISO and ELF tests"
    python3 -m unittest discover -b -q -s tests
    say "Progress snapshot and README table"
    python3 tools/progress_status.py --check
    say "Initialised data declarations and placements"
    python3 tools/data_places.py --check
    python3 tools/data_in_c.py check
    say "Boot tables"
    python3 tools/boot_promotion_audit.py --check
    python3 tools/boot_zero_padding.py --check
    python3 tools/handwritten_asm.py
    say "Labelled ByteMatch estimate"
    python3 tools/bytematch_estimate.py --write
    python3 tools/bytematch_estimate.py --check
    say "Level functions: inventory, names, shapes"
    python3 tools/level_function_inventory.py --check
    python3 tools/level_function_names.py --check
    python3 tools/function_roles.py --check
    python3 tools/level_function_bounds.py --check
    python3 tools/level_accepted_shapes.py --check
    say "Level boundaries and translation leads"
    local tool
    for tool in level_ghidra_crosscheck level_translation_families level_flow_ranges \
        level_full_module_flow level_boundary_coverage level_called_boundaries \
        level_family_identity level_split_dedupe; do
        python3 "tools/$tool.py" --check
    done
    say "Documentation: figures, links, text encoding"
    python3 tools/check_doc_figures.py
    python3 tools/check_doc_links.py
    python3 tools/check_text_encoding.py
    say "No game data or build output"
    python3 tools/check_repository.py
}

# --- progress ---

# The reports as the progress branch holds them: progress/'s layout.
stage_reports() {
    rm -rf "$reports"
    mkdir -p "$reports/pal"
    cp progress/report.json progress/functional.json "$reports/"
    cp progress/pal/report.json "$reports/pal/"
    python3 .crow/scripts/reports.py index "$reports" SCUS_976.15 \
        SCUS_976.15=report.json,functional.json SCES_550.19=pal/report.json
}

# The committed reports (progress/, tools/gen_progress_report.py). No disc is needed.
job_progress() {
    if [ "$event" = pull_request ]; then
        say "Function roles for changed sources"
        python3 tools/function_roles.py --check --base "origin/$CI_COMMIT_TARGET_BRANCH"
    fi
    say "The committed reports are current"
    quiet progress python3 tools/gen_progress_report.py --check
    echo "current"
    stage_reports
    check_reports
}

# --- build ---

# Each disc the agent has: its programs dumped and checked against the committed tables, and the
# primary's boot symbols and modules against their catalogues. The gates (docs/build/building.md)
# do not run here: they start SN's Windows assembler and linker straight from their pinned files,
# which a Linux agent cannot do. Nothing from a disc leaves the agent.
job_build() {
    local version image found=0 boot
    for version in "${versions[@]}"; do
        # shellcheck disable=SC2086 # the table's two words
        if ! image=$(find_disc ${discs[$version]} 2> "$out/disc.txt"); then
            say "$version: no disc"
            cat "$out/disc.txt"
            continue
        fi
        say "$version: $image"
        quiet "dump-$version" python3 tools/versions.py dump --version "$version" --image "$image"
        python3 tools/versions.py check --version "$version" --image "$image"
        if [ "$version" = us ]; then
            boot=baserom/us/SCUS_976.15
            [ -f "$boot" ] || boot=baserom/SCUS_976.15
            python3 tools/boot_symbols.py catalogue "$boot"
            python3 tools/rel.py catalogue "$image"
        fi
        found=$((found + 1))
    done
    if [ "$found" = 0 ]; then
        echo "no disc on this agent: nothing was checked (.crow/README.md, Discs)" >&2
        exit 1
    fi
    say "The tables equal the committed ones"
    if ! git diff --quiet -- config progress; then
        git diff --stat -- config progress >&2
        echo "these differ from what is committed (docs/build/building.md)" >&2
        exit 1
    fi
    echo "equal; the gates are not run on Linux agents (.crow/README.md, Discs)"
}

# --- the job ---

case $job in
    publish)
        [ -n "$forgejo_repo_token" ] || { echo "publish needs the forgejo_repo_token secret (.crow/README.md)" >&2; exit 1; }
        setup_pixi
        ;;
    checks | progress | build) setup_pixi ;;
    *)
        echo "unknown job: $job" >&2
        exit 2
        ;;
esac
merge_target
"job_$job"
