# MineNX Toggle 1.2.0

The updater is a libnx framebuffer application with an embedded font and offline previews. It checks the HTTPS manifest at
`https://raw.githubusercontent.com/Adamqqaa/MineNX/main/updates/home.txt`.
The three fields are a numeric X.Y.Z version, archive size in bytes and lowercase SHA-256.
Version X.Y.Z selects the release tag vX.Y.Z-home and asset MineNX-HOME.zip.
The GitHub account and HTTPS trust chain are trusted. The digest checks integrity, not an independent signature.

## Build and test

Use the SDK described in the main README with libcurl, zlib, libnx, FreeType, HarfBuzz, libpng and bzip2. The UI uses DejaVu Sans (see ../DejaVu-LICENSE).
The host tests use OpenSSL and LZ4. Run from the repository root.

```sh
curl -fL https://github.com/Adamqqaa/PersonaNX/releases/download/v2.0/PersonaNX-HOME.zip -o persona-home.zip
(cd home && bash build.sh)
bash toggle/build.sh
python3 toggle/package.py 0.23.1 persona-home.zip
bash toggle/test.sh
python3 toggle/test-input.py
# Optional macOS preview with pkg-config, freetype2 and sips
bash toggle/preview.sh
```

The base ZIP is pinned by digest. Its unmodified qlaunch daemon, menu descriptor and frontend selector come from [PersonaNX v2.0](https://github.com/Adamqqaa/PersonaNX/tree/09001a41fe8fd492265bd2ebabff05483261666e), GPL-3.0. See that tree for the daemon source and build scripts. The menu itself is compiled from home/main.c. The startup, heap and clock code in boot.h and the on-demand hbloader preparation in hbl.cpp are adapted from the same project on 2026-12-18. Third-party game resources are not covered by the code licence.

## Publish another HOME version

Change the version in home/main.c, rebuild and package with a new X.Y.Z.
Keep the asset name and four ZIP entries unchanged. Test on emuMMC before general release.
Publish MineNX-HOME.zip under vX.Y.Z-home from the corresponding source commit.
Verify the download and digest before pushing the new updates/home.txt to main.
Do not reuse a tag. The NRO needs replacing only when the updater itself changes.

## Self-update releases

The X button reads `updates/toggle.txt` on main. Its format is the same as the HOME manifest, but it points to the NRO in `toggle-vX.Y.Z/MineNX-Toggle.nro`. Version numbers are compared numerically. The installed NRO is resolved from argv[0] below sdmc:/switch and its application metadata must match the running version.

1. Set a higher version in toggle/version.h, then run the following commands from the project root.
2. Publish the tested MineNX-Toggle.nro in a release tagged toggle-vX.Y.Z. Verify the public download against the local file.
3. Only then push updates/toggle.txt to main. Do not change the HOME manifest.

```sh
bash toggle/build.sh
python3 toggle/manifest.py
bash toggle/test-self.sh
python3 toggle/test-input.py
```

The host test runs the new updater logic against the old 1.1.0 NRO and the new binary in a temporary directory. Version 1.1.0 itself does not implement self-update.

## Recovery

For the installer, the backup is next to the NRO with a versioned suffix, for example `MineNX-Toggle.nro.1.2.0.bak`. In case of interrupted replacement, preserve both files before renaming the backup to the original filename. Do not run the .new file. The HOME restore command is separate.


The first backup is kept in sdmc:/config/MineNX/toggle. original.sha256 contains four 65-byte records in archive order. An empty record means the file was absent.
The original copies are npdm.bak, menu.bak, frontend.bak and daemon.bak.
Y restores them, including removal of newly installed files with no predecessor.
Restoration only covers the four ZIP files. It does not undo settings changes.
Staging checks and rename rollback handle normal I/O errors. A power cut is not atomic across multiple files. Keep the microSD accessible and retain the .mnx-old files in case of interruption.
