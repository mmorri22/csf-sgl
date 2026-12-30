# Source this file to use Cobra:
#   source /escnfs/courses/fa26-cse-20133.01/public/cobra/cobra_env.sh
#
# This is the file cobra_setup.sh writes on student13. Only the paths differ:
# on Space Grade Linux, cobra and scope_check are already in /usr/bin.
export C_BASE=/usr/share/cobra/rules

# p10check: run the Power of Ten rule set and show only the summary.
# (Full details are always written to _P10_.txt in the current folder.)
p10check() {
	if [ $# -eq 0 ]; then
		echo "Usage: p10check file1.c [file2.c ...]" >&2
		return 1
	fi
	local out
	out="$(cobra -f p10 "$@" 2>&1)"
	if echo "$out" | grep -q ":: "; then
		echo "$out" | grep -E "Rule 5: counted|:: |detailed results" | sed -E "s/^<[0-9]+>//"
	else
		echo "No Power of Ten violations found."
	fi
}
