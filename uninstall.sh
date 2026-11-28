#!/bin/bash

sudo systemctl disable --now systemd-logrv.service

sudo pacman -Rns systemd-logrv

sudo systemctl daemon-reload
sudo systemctl reset-failed systemd-logrv.service 2>/dev/null
pacman -Qs systemd-logrv
which systemd-logrv
ls /usr/lib/systemd/system/systemd-logrv.service
systemctl status systemd-logrv.service
sudo find /etc/systemd /usr/lib/systemd -name '*logrv*'
pgrep -a systemd-logrv
