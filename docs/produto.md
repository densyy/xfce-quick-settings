# Decisões de produto — xfce-quick-settings

Decisões que estavam em comentários e não podem voltar ao código. Cada item tem 1-3 linhas.

- Thread Wi-Fi/BT: nmcli e bluetoothctl só rodam no worker; UI só lê cache. Evita travar a interface.
- Telemetria sem spawn na pintura: tile usa estado em memória; dado ausente mostra stale, nunca dispara processo.
- Spawn gate Bluetooth: só MAC estrito AA:BB:CC:DD:EE:FF dispara comando; nome igual a MAC nunca dispara. Evita injeção.
- Cache e single-flight: lista BT vale 3h; mesma MAC tem 1 voo com expiração de 30s. Evita flood de bluetoothctl.
- Fallback de link: até 3 leituras `info` espaçadas fecham o link se o evento D-Bus não chegar. Garante feedback sem travar.
- Disco: ignora remotas, loop, fuse (exceto fuseblk), blocos menores que 1GB e reserva root. Uso = total menos livre real.
- Swap agrega em uma linha e chave de mounts é só parse sem statvfs. Reconstrói blocos só quando a chave muda.
- Lista Wi-Fi difere por SSID e atualiza a linha no lugar. GTK3 não reordena; clique único já conecta.
- Versão única em `qs-core.h` espelhada no desktop. Toda mudança de IA sobe PATCH, recurso novo sobe MINOR.
