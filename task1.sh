PIPE="system_log.fifo"
mkfifo $PIPE

cleanup() {
    rm -f $PIPE
    kill 0
}
# przechwytuje sygnal zakonczenia
trap cleanup SIGINT EXIT

# podpowloka
(
    while true; do
        if read line < $PIPE; then
            echo "[LOG] : $line"
        fi
    done
) & # uruchamia w tle podpowloke

sleep 1
echo "Awaria zasilania" > $PIPE
sleep 1
echo "Restart systemu" > $PIPE
sleep 1
echo "System gotowy" > $PIPE

sleep 2