claim: 0x________

<!-- One line above per function, or several addresses on a line: that is your claim. Put 10 to 50 functions into one
     pull request rather than opening one for each. -->

## What wrote the code

<!-- "by hand", or the model or tool. Several are fine. -->

## Anything else that changed

<!-- Headers, struct layouts, renamed members: what shows that the new one is right? -->

## Checklist

- [ ] `python3 tools/check.py <address>` says EXACT or LAYOUT for each claimed function, and `--record` wrote it down
- [ ] `python3 tools/ci/gate.py` says PASSED
- [ ] No inline assembly, no `goto`; nothing from Microsoft (binaries, symbol files, headers, listings) is in the commits
- [ ] Nothing here comes from leaked or confidential source code
