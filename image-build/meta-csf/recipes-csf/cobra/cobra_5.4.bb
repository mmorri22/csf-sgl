SUMMARY = "Cobra interactive static source code analyzer"
DESCRIPTION = "Developed at NASA/JPL by Gerard Holzmann. Includes the Power of Ten, \
JPL and MISRA rule sets, and the helper programs those rule sets call."
HOMEPAGE = "https://github.com/nimble-code/Cobra"
LICENSE = "BSD-3-Clause"
LIC_FILES_CHKSUM = "file://doc/License;md5=4b39c10f73c0670aa1c3440a4fa8896b"

# Cobra as of 9 November 2026. Its output matches the course readings. The next
# change (411e7ab, 16 November) prints extra lines and renumbers every rule.
SRC_URI = "git://github.com/nimble-code/Cobra.git;protocol=https;nobranch=1"
SRCREV = "e307aed6eed09d2989810ca6862be18a346fca81"
S = "${WORKDIR}/git"

DEPENDS = "bison-native"

# Cobra's makefiles set their own CFLAGS with -Werror, so the Yocto flags go in
# through CC. -O2 is required: one target has no -O flag of its own, and
# _FORTIFY_SOURCE without optimization is a warning, which -Werror makes fatal.
CSF_CC = "${CC} -O2 -g ${DEBUG_PREFIX_MAP} ${LDFLAGS}"

do_compile() {
    oe_runmake -C ${S}/src CC="${CSF_CC}" all c.ar
    # The makefile runs the build computer's "ar"; rebuild the index for the target
    ${RANLIB} ${S}/src/c.ar
    cp ${S}/src/c.ar ${S}/src_app/c.ar
    # src_app/makefile links Cobra's library through LDFLAGS, but only when LDFLAGS
    # is unset, and Yocto always sets it. So pass the library in explicitly.
    oe_runmake -C ${S}/src_app CC="${CSF_CC}" LDFLAGS="c.ar -pthread" cwe scope_check find_taint json_convert duplicates
}

do_install() {
    install -d ${D}${bindir} ${D}${datadir}/cobra
    install -m 0755 ${S}/src/cobra ${D}${bindir}
    # The p10 rule set calls scope_check. If it is missing, Cobra keeps going
    # and part of Rule 6 (smallest possible scope) is silently not checked.
    for tool in cwe scope_check find_taint json_convert duplicates; do
        install -m 0755 ${S}/src_app/$tool ${D}${bindir}
    done
    cp -R --no-dereference --preserve=mode,links ${S}/rules ${D}${datadir}/cobra/
    find ${D}${datadir}/cobra -type f -exec chmod 0644 {} +
}

FILES:${PN} += "${datadir}/cobra"
