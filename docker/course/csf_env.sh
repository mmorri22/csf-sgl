# Computing in Spaceflight: course environment for Space Grade Linux
# This file is loaded automatically each time you enter the container.

export CSF_HOME=/opt/csf

# Cobra and p10check, from the same file the course Makefiles use
. /escnfs/courses/fa26-cse-20133.01/public/cobra/cobra_env.sh

case ":$PATH:" in
	*":$CSF_HOME/bin:"*) ;;
	*) export PATH="$CSF_HOME/bin:$PATH" ;;
esac

# The course compiler flags. The Makefiles spell these out; the variables are for
# compiling by hand:   gcc $CSF_CFLAGS lab.c -o lab -lm
export CSF_CFLAGS="-std=c2x -O2 -g -Wall -Wextra -Wconversion -Wshadow -Werror"
export CSF_CFLAGS_O0="-std=c2x -O0 -g -Wall -Wextra -Wconversion -Wshadow -Werror"
export CSF_SANITIZE="-fsanitize=address,undefined"

PS1='csf-user@sgl:\w\$ '
