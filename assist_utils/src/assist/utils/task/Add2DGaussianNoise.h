#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/Vec.h>
#include <random>
#include <cmath>

namespace assist::utils {

class Add2DGaussianNoise : public core::TaskNode {
public:
    core::DataLinkIn<std::vector<Vec2i>> d_input;
    core::DataLinkOut<std::vector<Vec2i>> d_output;
    core::Params<bool> d_updateNoise;
    core::Params<Vec2f> d_bias;
    core::Params<Vec2f> d_std;

    class Task_AddNoise : public core::LocalTask<Add2DGaussianNoise>,
                          public core::TaskRequirement<core::TaskRequirement_Connected>,
                          public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation> {
    public:
        Task_AddNoise(const core::BaseInitTask& init)
        : LocalTaskType(init) {}

        void on_modification(core::TaskEvent_Modification *) override {
            m_distribution_x = std::normal_distribution<double>(owner()->d_bias.getValue()[0], owner()->d_std.getValue()[0]);
            m_distribution_y = std::normal_distribution<double>(owner()->d_bias.getValue()[1], owner()->d_std.getValue()[1]);

            if (owner()->d_updateNoise.getValue() || owner()->d_input.getValue().size() != m_noise.size()) {
                m_noise.resize(owner()->d_input.getValue().size());
                for (unsigned i = 0; i < m_noise.size(); ++i) {
                    m_noise[i] = Vec2i(std::round(m_distribution_x(m_generator)), std::round(m_distribution_y(m_generator)));
                }
            }

            auto& output = owner()->d_output.beginEdit();
            output.resize(owner()->d_input.getValue().size());
            for (unsigned i = 0; i < output.size(); ++i) {
                output[i] = m_noise[i] + owner()->d_input.getValue()[i];
            }
            owner()->d_output.endEdit();
        }

        void on_validation(core::TaskEvent_TaskValidation *) override {
            on_modification(NULL);
        }

    private:
        std::random_device m_generator;
        std::normal_distribution<double> m_distribution_x;
        std::normal_distribution<double> m_distribution_y;
        std::vector<Vec2i> m_noise;
    };

    Task_AddNoise m_task;

    Add2DGaussianNoise()
    : d_input(initLink(&d_input, "input", "Input 2D points"))
    , d_output(initLink(&d_output, "output", "Output 2D points with added Gaussian noise"))
    , d_updateNoise(initParams(&d_updateNoise, true, "updateNoise", "Whether to update the noise each execution"))
    , d_bias(initParams(&d_bias, Vec2f(0,0), "bias", "Mean of Gaussian noise in x and y"))
    , d_std(initParams(&d_std, Vec2f(1,1), "std", "Standard deviation of Gaussian noise in x and y"))
    , m_task(_init("Compute", "Add Gaussian noise to 2D points"))
    {
        m_task.addRequirementsConnected({&d_input,&d_output});
    }

    const char * getHelp() const override {
        return "Add2DGaussianNoise: adds Gaussian noise to a vector of 2D points with configurable mean and standard deviation.";
    }
};

}
