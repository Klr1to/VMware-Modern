# VMware Modern

An unofficial dark GTK3 theme and UI module for VMware Workstation on Linux. It adds consistent icons, resizable panels and clearer controls on KDE Plasma with XWayland.

[Инструкция на русском](#установка-на-linux)
![[docs/MyComputer.png|VM summary with a movable divider and green Start action]]
## What changes

- The toolbar, library, device list and preferences use matching outline icons. Start turns green when available on a VM tab. VM actions appear gray on My Computer.
- Drag the divider between Devices and the preview, or adjust the panel width in Hardware and Options. Hover over a shortened summary to see its full value.
- Home uses a light wordmark on a matte background. The GTK menu spacing keeps the KDE right-click workaround for bug 525984.

![VM summary with a movable divider and green Start action](docs/Devices.png)

## Compatibility

Tested with Workstation Pro 26H1 26.0.1 (build 25688693), English UI, Arch Linux, GTK 3.24.52 and KDE Plasma Wayland at 150% scaling (144 DPI). The launcher uses X11 through XWayland and lets VMware select its usual mix of system GTK3 and bundled gtkmm.

The module runs inside the Workstation UI. It relies on GTK widget layouts, English column titles and icon names. Other releases or translations may need adjustments. The gray toolbar state is visual only. It does not change VMware permissions or power operations.

## Install

Install VMware Workstation separately. You need Python 3.9+, a C compiler, pkg-config, GTK 3.24 development files and the adw-gtk3-dark theme. On Wayland, enable XWayland. On the tested Arch system, the dependencies can be installed with the following command.

```sh
sudo pacman -S --needed gcc pkgconf gtk3 python adw-gtk-theme xorg-xwayland
```

Download the ZIP, extract it and open a terminal in the folder containing `install.sh`. Review the source before loading the module. Run these commands as your normal user.

```sh
sh install.sh --check
sh install.sh
```

The check compiles in a temporary directory. Installation builds the module locally, saves any previous files and adds a separate **VMware Modern** launcher. The stock VMware launcher remains available. No VMware binaries, virtual machine configurations or global KDE settings are edited.

Exit the Workstation UI completely before opening **VMware Modern**. If guests are running, keep them running in the background when prompted. A second launch can reuse the old UI process. You can also launch from Bash or fish with the following command.

```sh
~/.local/bin/vmware-modern
```

## Update and uninstall

Run `sh install.sh` from the new version to update. To inspect the installation or restore the files that existed before the first managed install, use the commands below.

```sh
sh install.sh --status
sh uninstall.sh
```

The installer stops if managed files have changed. After reviewing them, you can use `sh install.sh --force` or `sh uninstall.sh --force` to back up and replace those changes. Backups remain in the state directory. If Workstation fails to open, exit the UI and start the original `vmware` command.

| Purpose | Default path |
| --- | --- |
| Theme and compiled module | `~/.local/share/themes/VMwareModern/` |
| Launcher | `~/.local/bin/vmware-modern` |
| Desktop entry | `~/.local/share/applications/vmware-modern.desktop` |
| Installation record and backups | `~/.local/state/vmware-modern/` |

The data and state directories respect `XDG_DATA_HOME` and `XDG_STATE_HOME`. Use the same values for installation, launch and removal. The optional footer logo uses the existing VMware asset under `/usr/lib/vmware/share/pixmaps/`.

## Установка на Linux

VMware Modern меняет оформление VMware Workstation только для текущего пользователя. Проверено на Arch Linux, KDE Plasma Wayland и Workstation 26.0.1 с английским интерфейсом. Для других версий и переводов часть изменений может не сработать.

1. Установите VMware Workstation и зависимости из раздела [Install](#install). Распакуйте архив и откройте терминал в папке с `install.sh`.
2. Выполните `sh install.sh --check` для пробной сборки, затем `sh install.sh` для установки. Сам установщик запускайте без sudo.
3. Полностью закройте интерфейс VMware. Если есть работающие ВМ, выберите сохранение их работы в фоне. Откройте **VMware Modern** в меню приложений или выполните `~/.local/bin/vmware-modern`.

Для обновления повторите установку из новой папки. Команда `sh install.sh --status` покажет версию и путь к исходным файлам. Команда `sh uninstall.sh` восстановит состояние до первой установки. Резервные копии останутся на диске. При проблемах запустите обычную команду `vmware`.

## License

[MIT](LICENSE) applies to the project code. VMware Workstation and its branding belong to their respective owners. This independent project is not affiliated with or endorsed by VMware or Broadcom. The screenshots illustrate the interface. VMware binaries and original theme assets are not bundled.
