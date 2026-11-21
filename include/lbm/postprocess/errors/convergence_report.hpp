#pragma once

#include <array>
#include <cstddef>
#include <iomanip>
#include <sstream>
#include <string>
#include <string_view>

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>
#include <lbm/postprocess/errors/error_series.hpp>
#include <lbm/postprocess/errors/rates.hpp>


namespace lbm::postprocess {

    namespace detail {

        inline constexpr std::size_t num_columns     = 1 + 3 * 2; // x_ref + (error, rate) per norm
        inline constexpr std::size_t column_width    = 14;
        inline constexpr int         error_precision = 4;
        inline constexpr int         rate_precision  = 3;

        [[nodiscard]] inline std::string centered(std::string_view text, std::size_t width) {
            if (text.size() >= width)
                return std::string(text);
            const std::size_t pad_total = width - text.size();
            const std::size_t pad_left  = pad_total / 2;
            const std::size_t pad_right = pad_total - pad_left;
            return std::string(pad_left, ' ') + std::string(text) + std::string(pad_right, ' ');
        }

        [[nodiscard]] inline std::string formatScientific(Real value) {
            std::ostringstream oss;
            oss << std::scientific << std::setprecision(error_precision) << value;
            return oss.str();
        }

        [[nodiscard]] inline std::string formatRate(Real value) {
            std::ostringstream oss;
            oss << std::fixed << std::setprecision(rate_precision) << value;
            return oss.str();
        }

        // M (= Nref - 1) is deduced directly from the array type here, instead of
        // taking Rates<Nref>::l1 and deducing Nref back out of it: Nref would sit
        // inside the array-bound expression (Nref - 1), which is a non-deduced context.
        template <std::size_t M>
        [[nodiscard]] std::string rateCell(const std::array<Real, M>& rate_values, std::size_t i) {
            return (i == 0) ? std::string("--") : formatRate(rate_values[i - 1]);
        }

        [[nodiscard]] inline std::string separatorLine() {
            std::string line = "+";
            for (std::size_t i = 0; i < num_columns; ++i)
                line += std::string(column_width, '-') + "+";
            return line;
        }

        [[nodiscard]] inline std::string makeRow(const std::array<std::string, num_columns>& cells) {
            std::string row = "|";
            for (const std::string& cell : cells)
                row += centered(cell, column_width) + "|";
            return row;
        }

    } // namespace detail


    template <std::size_t Nref>
    void printConvergenceTable(const ErrorSeries<Nref>& series, std::string_view header, std::string_view x_label = "x_ref") {
        const Rates<Nref> rates = series.computeRates();
        const std::string sep   = detail::separatorLine();

        tbx::io::print("--- ", header, " ---");
        tbx::io::print(sep);
        tbx::io::print(detail::makeRow({
            std::string(x_label), "||e||_L1", "p_L1", "||e||_L2", "p_L2", "||e||_Linf", "p_Linf"
        }));
        tbx::io::print(sep);

        for (std::size_t i = 0; i < Nref; ++i) {
            tbx::io::print(detail::makeRow({
                detail::formatScientific(series.xRefs()[i]),
                detail::formatScientific(series.l1()[i]),
                detail::rateCell(rates.l1, i),
                detail::formatScientific(series.l2()[i]),
                detail::rateCell(rates.l2, i),
                detail::formatScientific(series.lInf()[i]),
                detail::rateCell(rates.linf, i)
            }));
        }
        tbx::io::print(sep);
    }

} // namespace lbm::postprocess