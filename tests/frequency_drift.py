from software.src.test_controller import TestController

if __name__ == "__main__":
    controller = TestController("software/config/tests.yaml")
    controller.run_test("frequency_drift")
    controller.close()