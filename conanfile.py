from conan import ConanFile
from conan.tools.meson import MesonToolchain
from conan.tools.gnu import PkgConfigDeps


class ParticleSimulation(ConanFile):
    name = "particle-simulation-engine"
    version = "0.1.0"
    package_type = "application"

    settings = "os", "arch", "compiler", "build_type"

    requires = (
        "glm/1.0.1",
        "gtest/1.15.0",
        "raylib/6.0",
    )

    def generate(self):
        tc = MesonToolchain(self)
        tc.generate()

        pkg_config = PkgConfigDeps(self)
        pkg_config.generate()
