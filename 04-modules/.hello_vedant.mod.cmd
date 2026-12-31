savedcmd_hello_vedant.mod := printf '%s\n'   hello_vedant.o | awk '!x[$$0]++ { print("./"$$0) }' > hello_vedant.mod
