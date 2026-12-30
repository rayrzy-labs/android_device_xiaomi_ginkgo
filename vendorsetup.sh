# Replace the sm8150 HALs only when a different checkout is present.
ginkgo_fetch_hal() {
    local name="$1"
    local dir="hardware/qcom-caf/sm8150/$name"
    local url="https://github.com/rayrzy-labs/android_hardware_qcom_$name"
    local tmp="$dir.tmp"

    if [ -e "$dir/.git" ] && git -C "$dir" config --get-regexp 'remote\..*\.url' | grep -qF "$url"; then
        return 0
    fi

    # Never delete a checkout that holds uncommitted work
    if [ -e "$dir/.git" ] && [ -n "$(git -C "$dir" status --porcelain 2>/dev/null)" ]; then
        echo "ginkgo: $dir has local changes, not replacing it" >&2
        return 0
    fi

    rm -rf "$tmp"
    if git clone --depth=1 -b 10-sm8150 "$url" "$tmp"; then
        rm -rf "$dir"
        mv "$tmp" "$dir"
    else
        echo "ginkgo: failed to clone $url, keeping $dir" >&2
        rm -rf "$tmp"
    fi
}

for hal in audio display media; do
    ginkgo_fetch_hal "$hal"
done
unset hal
unset -f ginkgo_fetch_hal
