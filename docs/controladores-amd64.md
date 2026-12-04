# Cobertura de controladores AMD64

El fragmento `architectures/amd64/devices.config` exige estas opciones después de Kconfig. `scripts/check-driver-package` comprueba en el paquete real los drivers integrados, los módulos solicitados, los símbolos resueltos mediante System.map y el plan de dependencias de kmod. La auditoría es estática y no carga módulos en el anfitrión.

| Familia | Cobertura solicitada | Evidencia física pendiente |
| --- | --- | --- |
| Gráficos | i915 integrado y AMDGPU y Nouveau como módulos upstream | Probar PCI ID, pantalla, aceleración, firmware y reanudación. Nouveau se prueba con el controlador abierto. |
| Wi-Fi | Intel DVM/MVM, Realtek RTL8822CE/RTL8852BE, MediaTek MT7921 PCIe (incluidos dispositivos AMD RZ basados en ese chip) y Atheros ath9k | Probar cada PCI ID, firmware, asociación, transferencia y reconexión. |
| Audio y Bluetooth | HDA Intel integrado, USB Audio y btusb como módulos | Probar códecs, dispositivos USB y conexión/reanudación Bluetooth. |
| Ethernet | e1000e y r8169 integrados, igc modular | Probar PCI ID, enlace y tráfico sostenido. e1000e tiene cobertura emulada en QEMU. |
| Almacenamiento | AHCI, xHCI y USB Storage integrados, NVMe y UAS modulares | QEMU cubre AHCI, NVMe y USB Storage. UAS real, disco raíz y gestión de energía siguen pendientes. |

Una opción efectiva acredita la configuración. Un módulo en el paquete acredita compilación. La presencia en `/proc/modules` acredita carga. Para confirmar un dispositivo real se requiere, además, el enlace al controlador en sysfs y una prueba funcional registrada para su PCI/USB ID.

Los binarios de firmware se obtienen mediante paquetes autorizados de la distribución. Usar `scripts/amd64-driver-audit` para consultar los nombres declarados, registrar los archivos que el equipo pide durante el arranque y comprobar licencias de cada archivo en [WHENCE de linux-firmware](https://gitlab.com/kernel-firmware/linux-firmware/-/blob/main/WHENCE). Intel, AMDGPU, Nouveau con GSP, Realtek, MediaTek y ciertos adaptadores Bluetooth pueden necesitar firmware específico. La base regulatoria Wi-Fi firmada se distribuye aparte. El repositorio conserva exclusivamente configuración y código propios.
