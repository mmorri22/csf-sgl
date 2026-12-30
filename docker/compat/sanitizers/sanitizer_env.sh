# On student13, sanitizer_setup.sh downloads Red Hat's ASan and UBSan packages, and
# this file points gcc at them. Space Grade Linux has both libraries where gcc already
# looks, so there is nothing to set. This file exists so that
# "source .../public/sanitizers/sanitizer_env.sh" works the same way in both places.
