import com.android.build.api.artifact.SingleArtifact
import java.util.Properties
import java.util.zip.ZipFile

// port/tools/package.py android gets SDL and libadrenotools into build/release/ and starts this
plugins {
    id("com.android.application")
}

val top = rootProject.file("../..")
val sdl = File(top, "build/release/android/SDL3-3.4.16")
val adrenotools = File(top, "build/release/android/libadrenotools")

// Signing a release: keystore.properties, see keystore.properties.example. Without it the .apk isn't signed
val keys = Properties().apply {
    val file = rootProject.file("keystore.properties")
    if (file.exists()) file.inputStream().use { load(it) }
}
val signed = keys.getProperty("storeFile") != null

// The version is that of the PC's downloads: 1.2.3 is 10203
val version: String = Regex("""project\(bulkslash VERSION ([0-9]+\.[0-9]+\.[0-9]+)""")
    .find(File(top, "port/CMakeLists.txt").readText())?.groupValues?.get(1) ?: throw GradleException("No version in port/CMakeLists.txt")

android {
    namespace = "io.github.wootbeer.bulkslash"
    compileSdk = 35
    ndkVersion = "28.2.13676358"
    enableKotlin = false

    defaultConfig {
        applicationId = "io.github.wootbeer.bulkslash"
        minSdk = 30
        targetSdk = 35
        versionCode = version.split(".").map { it.toInt() }.let { it[0] * 10000 + it[1] * 100 + it[2] }
        versionName = version
        ndk {
            abiFilters += "arm64-v8a"
        }
        externalNativeBuild {
            cmake {
                arguments += listOf("-DANDROID_STL=c++_shared", "-DCMAKE_BUILD_TYPE=Release",
                    "-DCMAKE_DISABLE_FIND_PACKAGE_SDL3=ON", "-DFETCHCONTENT_SOURCE_DIR_SDL3=${sdl.invariantSeparatorsPath}",
                    "-DADRENOTOOLS=${adrenotools.invariantSeparatorsPath}")
                targets += listOf("bulkslash", "hook_impl", "main_hook")
            }
        }
    }

    signingConfigs {
        if (signed) {
            create("release") {
                storeFile = rootProject.file(keys.getProperty("storeFile"))
                storePassword = keys.getProperty("storePassword")
                keyAlias = keys.getProperty("keyAlias")
                keyPassword = keys.getProperty("keyPassword")
            }
        }
    }

    buildTypes {
        // for tests: as fast as a release, and beside one on the same phone
        debug {
            applicationIdSuffix = ".test"
        }
        release {
            isMinifyEnabled = false
            if (signed) {
                signingConfig = signingConfigs.getByName("release")
            }
        }
    }

    packaging {
        jniLibs {
            useLegacyPackaging = true               // libadrenotools needs its hooks as files
            keepDebugSymbols += "**/libmain.so"     // the names of the routines, for the reports of crashes
        }
    }

    sourceSets {
        getByName("main") {
            java.directories.add("${sdl.path}/android-project/app/src/main/java")
        }
    }

    externalNativeBuild {
        cmake {
            path = File(top, "port/CMakeLists.txt")
            version = "3.31.6"
        }
    }

    lint {
        abortOnError = false
    }
}

abstract class CollectLicenses : DefaultTask() {
    @get:InputFiles
    abstract val from: ConfigurableFileCollection

    @get:OutputDirectory
    abstract val to: DirectoryProperty

    @TaskAction
    fun collect() {
        val folder = to.get().dir("licenses").asFile
        folder.deleteRecursively()
        folder.mkdirs()
        from.forEach { it.copyTo(folder.resolve("${it.parentFile.name}-${it.name}"), overwrite = true) }
    }
}

val licenses = tasks.register<CollectLicenses>("collectLicenses") {
    from.from(File(top, "COPYING"), File(sdl, "LICENSE.txt"), File(adrenotools, "LICENSE"), File(adrenotools, "lib/linkernsbypass/LICENSE"))
    to.set(layout.buildDirectory.dir("generated/licenses"))
}

// Nothing of the player's disc may be in the .apk
abstract class NoGameFiles : DefaultTask() {
    @get:InputFiles
    abstract val folder: DirectoryProperty

    @TaskAction
    fun check() {
        folder.get().asFileTree.matching { include("**/*.apk") }.forEach { apk ->
            ZipFile(apk).use { zip ->
                val bad = zip.entries().asSequence().map { it.name }.filter {
                    it.lowercase().substringAfterLast('.') in listOf("chd", "cue", "iso", "bin", "cpk", "st1", "all") }.toList()
                if (bad.isNotEmpty()) throw GradleException("The .apk has files of the game: $bad")
            }
        }
    }
}

androidComponents {
    onVariants { variant ->
        variant.sources.assets?.addGeneratedSourceDirectory(licenses, CollectLicenses::to)
        val name = variant.name.replaceFirstChar { it.uppercase() }
        val check = tasks.register<NoGameFiles>("check${name}NoGameFiles") {
            folder.set(variant.artifacts.get(SingleArtifact.APK))
        }
        tasks.matching { it.name == "assemble$name" }.configureEach { dependsOn(check) }
    }
}
