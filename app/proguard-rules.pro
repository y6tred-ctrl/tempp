# Gson TЗ¦¬TВ¦-¦¦TВ TНTВ¦¬ ¦¦¦¬¦-TБTБTЛ TЗ¦¦TА¦¦¦¬ TА¦¦TД¦¬¦¦¦¦TБ¦¬TО тАФ R8 ¦-¦¦ ¦+¦-¦¬¦¦¦¦¦- ¦¬TЕ ¦¬¦¦TА¦¦¦¬¦-¦¦¦-¦-¦-TЛ¦-¦-TВTМ/¦-TЛ¦¦¦¬¦+TЛ¦-¦-TВTМ
-keep class com.personal.flacdriveplayer.DriveSource { *; }
-keep class com.personal.flacdriveplayer.DriveFolder { *; }
-keep class com.personal.flacdriveplayer.DriveTrack { *; }
-keep class com.personal.flacdriveplayer.FoldersResponse { *; }
-keep class com.personal.flacdriveplayer.FilesResponse { *; }
-keep class com.google.gson.reflect.TypeToken { *; }
-keep class * extends com.google.gson.reflect.TypeToken
-keepattributes Signature, *Annotation*
# Gson 2.10.1 TБTБTЛ¦¬¦-¦¦TВTБTП ¦-¦- sun.misc.Unsafe, ¦¦¦-TВ¦-TА¦-¦¦¦- ¦-¦¦TВ ¦-¦- Android
-dontwarn sun.misc.**

# Reader.read ¦-TЛ¦¬TЛ¦-¦-¦¦TВTБTП ¦¬¦¬ ¦-¦-TВ¦¬¦-¦-¦-¦¦¦- ¦¦¦-¦+¦- TЗ¦¦TА¦¦¦¬ JNI (GetMethodID)
-keep interface com.personal.flacdriveplayer.WavpackNative$Reader { *; }
