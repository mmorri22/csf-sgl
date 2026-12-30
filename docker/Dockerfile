# Space Grade Linux course container for Computing in Spaceflight
#
# rootfs-amd64.tar.gz and rootfs-arm64.tar.gz are made by image-build/csf-build-image.
# They hold all of Space Grade Linux plus gcc, the sanitizers, valgrind and Cobra.
# Everything below them is course configuration, which rebuilds in seconds.
FROM scratch
ARG TARGETARCH
ADD rootfs-${TARGETARCH}.tar.gz /

# Programs built for other Linux systems, such as the server VS Code copies into the
# container, look for the x86-64 loader in /lib64. Space Grade Linux keeps it in /lib.
# loader-amd64.tar holds one link, /lib64 -> lib. loader-arm64.tar is empty, because
# the ARM loader is already where those programs look.
ADD loader-${TARGETARCH}.tar /

# The course C environment
COPY course/ /opt/csf/

# The student13 paths, so existing course Makefiles and readings work unchanged
COPY compat/ /escnfs/courses/fa26-cse-20133.01/public/

# Loads the environment in every login shell
COPY course/csf_env.sh /etc/profile.d/csf_env.sh

ENV LANG=en_US.UTF-8 TZ=America/New_York EDITOR=vim \
    CSF_HOME=/opt/csf C_BASE=/usr/share/cobra/rules \
    PATH=/opt/csf/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin

USER csf-user
WORKDIR /home/csf-user
# Enter with ./csf-run-docker, which also turns off address randomization for the
# GCC 13 sanitizers. That needs --security-opt seccomp=unconfined, which a plain
# "docker run" does not set, so this default shell leaves randomization on.
CMD ["/bin/bash", "-l"]
