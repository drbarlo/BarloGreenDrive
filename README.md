# Dr. Barlo Green Drive v1.1 (Windows 64-bit VST3)

Softube Marshall ve diğer amfi simülatörlerinin önünde kullanılmak üzere tasarlanmış; **Ibanez TS-808** ve **Nobels ODR-1** devrelerini, **BASS CUT** anahtarını ve kırpma sonrası **666 Hz Çift Butterworth Shelf** (`<666` / `666>`) katını tek yeşil pedalda birleştiren tamamen algoritmik, 4x oversampling'li VST3 overdrive eklentisi.

## Özellikler
- **TS-808 Devresi:** Op-amp geri besleme döngüsünde gerçek Shockley diyot (1S1588 / 1N914) yumuşak kırpma, `720 Hz` kesim, orijinal temiz alt-frekans/pena karışımı (*non-inverting clean blend*) ve aktif Tone devresi.
- **Nobels ODR-1 Devresi:** Geniş bantlı (`~130 Hz`) doğal kazanım katı, şaseye bağlı 1N4148 diyot kırpma ve `~800 Hz` ekseninde tiz ile bası birlikte şekillendiren otantik **Spectrum** kontrolü.
- **Pre-Clipping BASS CUT Anahtarı:** ODR-1 BC tarzı `~220 Hz` alt kesim (humbucker + Marshall önünde alt-bas şişmesini anında sıkılaştırır); 808 modunda temiz sinyal yolundaki sub-basları (`140 Hz`) temizler.
- **Post-Clipping 666 Hz Split Shelf (`<666` / `666>`):** `±12 dB` aralığında, 64-bit çift duyarlıklı Cytomic TPT SVF Butterworth (`Q = 0.7071`) çift raf EQ. `0 dB`'de tam birim kazanç (sıfır renklendirme); Way Huge Green Rhino mantığıyla kırpma katının hissini bozmadan alt gövdeyi ve üst ısırığı bağımsız şekillendirir.
- **4x Oversampling + Tıkırtısız Geçiş:** Yüksek gain'de sıfır aliasing; 808 <-> ODR-1 geçişinde ve true-bypass'ta tamamen tıkırtısız geçiş.

## GitHub Actions ile Windows 64-bit `.vst3` Derleme
1. GitHub'da **`BarloGreenDrive`** adında yeni bir **Public** repo açın (lisans: **GNU AGPLv3**).
2. Bu ZIP içindeki dosya ve klasörleri (`CMakeLists.txt`, `README.md`, `Source/...`) repoya yükleyin.
3. **Actions -> set up a workflow yourself** üzerinden `build.yml` içeriğini yapıştırıp commit edin.
4. Yeşil tik çıkınca **Artifacts**'ten inen ZIP'i açın — içinden sadece temiz **`Barlo Green Drive.vst3`** klasörü çıkacaktır (`.lib`/`.exp` artıkları ayıklanmıştır). Bu klasörü `C:\Program Files\Common Files\VST3\` içine kopyalayın.
