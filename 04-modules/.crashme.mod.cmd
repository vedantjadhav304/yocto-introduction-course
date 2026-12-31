savedcmd_crashme.mod := printf '%s\n'   crashme.o | awk '!x[$$0]++ { print("./"$$0) }' > crashme.mod
