# Settings shared by the csf scripts. The instructor edits this file once per semester.

csf_image="csf-sgl"						# name of the image on this computer
csf_tag="latest"						# image name on student computers: csf-sgl:latest
csf_version="sp27"						# semester version students download
csf_registry="ghcr.io/mmorri22/csf-sgl"	# where the finished image is published
csf_container="csf-sgl-container"		# name of the running container

# The Intel/AMD (x86) version, for exercises that need an x87 floating-point unit.
# csf-build-docker installs it on every computer, so all students use the same commands.
# On an Apple-processor Mac, Docker runs it by emulating an Intel processor.
csf_x86_tag="x86"						# csf-sgl:x86
csf_x86_container="csf-sgl-x86-container"

# Prints amd64 (Intel and AMD) or arm64 (Apple M-series), or stops
csf_arch() {
	case "$(uname -m)" in
		x86_64|amd64) echo amd64 ;;
		arm64|aarch64) echo arm64 ;;
		*) echo "ERROR: $(uname -m) processors are not supported" 1>&2; return 1 ;;
	esac
}

# Stops with directions if Docker is missing or not running
csf_need_docker() {
	if ! command -v docker > /dev/null 2>&1; then
		echo "ERROR: Docker is not installed. Complete Step 1 first." 1>&2
		exit 1
	fi
	if ! docker info > /dev/null 2>&1; then
		echo "ERROR: Docker is not running. Open Docker Desktop, wait for it to start, and try again." 1>&2
		exit 1
	fi
}
