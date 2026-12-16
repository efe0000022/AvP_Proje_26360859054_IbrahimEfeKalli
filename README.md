# Malzeme Laboratuvarı Isıl Deney Simülasyonu

**Algoritmalar ve Programlama – Proje Ödevi (2026-2027 Güz)**

- **Hazırlayan:** İbrahim Efe Kalli
- **Öğrenci No:** 26360859054
- **Çalışma şekli:** Bireysel

## Proje Hakkında

Bir malzeme mühendisinin laboratuvarda sekiz malzeme (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum, Cam) üzerinde ısıl deneyler yapmasını taklit eden, C dili ile yazılmış konsol tabanlı bir simülasyondur.

Program açılışta mühendisin adını ve sicil numarasını alır, ardından 9 deneylik bir menü sunar. Seçilen deney sekiz malzemenin her biri için hesaplanır, sonuçlar "deney tutanağı" biçiminde yazdırılır ve en yüksek / en düşük sonucu veren malzeme belirtilir.

## Deneyler

| No | Deney | Formül |
|---|---|---|
| 1 | Isı Miktarı | Q = m · c · ΔT |
| 2 | Sıcaklık Değişimi | ΔT = Q / (m · c) |
| 3 | Kütle Ölçümü | m = ρ · V |
| 4 | Isı Sığası | C = ρ · V · c |
| 5 | Boyca Uzama | ΔL = L₀ · α · ΔT |
| 6 | Hacimce Genleşme | ΔV = V₀ · 3α · ΔT |
| 7 | Isı İletimi | P = k · A · (T₁ − T₂) / d |
| 8 | Isıtıcı Süresi | t = m · c · ΔT / P |
| 9 | Isıl Denge (Kalorimetre) | T_son = (m₁c T₁ + m₂c_su T₂) / (m₁c + m₂c_su) |

## Kullanılan Teknikler

- Her deney ayrı bir fonksiyonda; diziler ve girdiler fonksiyonlara pointer olarak gönderilir
- Dizi erişimi yalnızca pointer aritmetiği ile (`*(dizi + i)`)
- Her deneyde sonuç dizisi `malloc` ile ayrılır, `free` ile serbest bırakılır
- Negatif girişler ternary operatör (`?:`) ile düzeltilir
- Sıfıra bölme, menü dışı seçim ve harf girişi için uyarı verip yeniden sorma

## Derleme ve Çalıştırma

```
gcc deney.c -o deney
./deney
```

Code::Blocks ile açılıp **F9** (Build and run) ile de çalıştırılabilir.

## Dosyalar

- `deney.c` – Programın kaynak kodu
- `26360859054_IbrahimEfeKalli.pdf` – Proje raporu
