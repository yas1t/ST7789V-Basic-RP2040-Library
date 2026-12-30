#!/bin/bash

cmake --build build

lsblk

echo "enter device name: "
read pico_device


mkdir pico_dir
sudo mount /dev/$pico_device pico_dir
sudo cp build/main.uf2 pico_dir
sudo umount /dev/$pico_device
