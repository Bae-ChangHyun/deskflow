# justperson94 Deskflow custom build

This fork stays protocol-compatible with upstream Deskflow and adds optional
macOS client reliability controls.

## Custom options

Open **Client Configuration** on macOS to find **macOS Reliability**:

- **Restart client core after waking from sleep** waits two seconds after a
  macOS wake event, then restarts a running client core.
- **Restart client core when memory exceeds the limit** checks resident memory
  once per minute and restarts the client core at the configured limit. The
  default limit is 1024 MiB.

Both options are disabled by default. The memory restart briefly interrupts the
connection, so use it only as a workaround for the unresolved macOS client
memory growth issue.

The fork also releases the macOS Pasteboard reference when a client screen is
destroyed.

## Sync with upstream

The local checkout uses these remotes:

- `origin`: `https://github.com/justperson94/deskflow.git`
- `upstream`: `https://github.com/deskflow/deskflow.git`

Update the custom branch with:

```bash
git switch custom/macos-client-watchdog
git fetch upstream
git merge upstream/master
git push origin custom/macos-client-watchdog
```

Resolve and test any merge conflicts before pushing. The custom changes do not
alter Deskflow's network protocol, so an official Linux build can be used with
the custom macOS build.

## macOS package

The fork's pull-request CI builds separate DMG artifacts for Apple Silicon and
Intel macOS. Download the matching `package-deskflow-macos-*` artifact from the
GitHub Actions run, extract it, open the DMG, and copy `Deskflow.app` to
`/Applications`.

For an unnotarized CI build, macOS may require:

```bash
xattr -cr /Applications/Deskflow.app
```

Remove the previous Deskflow entries from **Privacy & Security > Accessibility**
and grant access to the new build again.
