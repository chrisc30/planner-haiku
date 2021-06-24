#include <glib.h>
#include <locale.h>
#include "mrp-time.h"

static void
test_mrp_time_old_test() {
  mrptime t;

  /* setlocale (LC_ALL, ""); */

  t = mrp_time_compose (2002, 3, 31, 0, 0, 0);
  g_assert_cmpstr (mrp_time_to_string (t), ==, "20020331T000000Z");

  /* Test mrp_time_from_string */
  g_assert_cmpstr (mrp_time_to_string (mrp_time_from_string ("20020329", NULL)), ==, "20020329T000000Z");
  g_assert_cmpstr (mrp_time_to_string (mrp_time_from_string ("19991231", NULL)), ==, "19991231T000000Z");
  g_assert_cmpstr (mrp_time_to_string (mrp_time_from_string ("invalid", NULL)), ==, "19700101T000000Z");
}

static void
test_mrp_time_from_string() {
  gboolean success = FALSE;
  int year, month, day;
  MrpTime *t = mrp_time2_new ();

  /* Test YYYYMMDD */
  success = mrp_time2_set_from_string (t, "19700101");
  g_assert_true (success);

  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (1970, ==, year);
  g_assert_cmpint (1, ==, month);
  g_assert_cmpint (1, ==, day);

  /* Test YYYMMDDTHHMMSS */
  int hour, minute, sec;
  success = mrp_time2_set_from_string (t, "20200203T101112");
  g_assert_true (success);

  mrp_time2_get_date (t, &year, &month, &day);
  mrp_time2_get_time (t, &hour, &minute, &sec);

  g_assert_cmpint (2020, ==, year);
  g_assert_cmpint (2, ==, month);
  g_assert_cmpint (3, ==, day);
  g_assert_cmpint (10, ==, hour);
  g_assert_cmpint (11, ==, minute);
  g_assert_cmpint (12, ==, sec);

  /* Test YYYMMDDTHHMMSSZ */
  success = mrp_time2_set_from_string (t, "20100304T202122Z");
  g_assert_true (success);

  mrp_time2_get_date (t, &year, &month, &day);
  mrp_time2_get_time (t, &hour, &minute, &sec);

  g_assert_cmpint (2010, ==, year);
  g_assert_cmpint (3, ==, month);
  g_assert_cmpint (4, ==, day);
  g_assert_cmpint (20, ==, hour);
  g_assert_cmpint (21, ==, minute);
  g_assert_cmpint (22, ==, sec);

  mrp_time2_free (t);
}

static void
test_mrp_time_from_string_fails() {
  gboolean success = FALSE;
  MrpTime *t = mrp_time2_new ();

  /* End symbol is != Z */
  success = mrp_time2_set_from_string (t, "20100304T202122Y");
  g_assert_false (success);

  /* string with length != 15, 16, 8 */
  success = mrp_time2_set_from_string (t, "2020101");
  g_assert_false (success);

  /* unknown characters */
  success = mrp_time2_set_from_string (t, "202010i0");
  g_assert_false (success);

  success = mrp_time2_set_from_string (t, "20100304T202i22Z");
  g_assert_false (success);

  /* wrong date and time separator */
  success = mrp_time2_set_from_string (t, "20100304H202122Z");
  g_assert_false (success);
}

static void
test_mrp_time_to_string() {
  MrpTime *t = mrp_time2_new ();

  mrp_time2_set_date (t, 2021, 6, 23);

  g_assert_cmpstr (mrp_time2_to_string (t), ==, "20210623T000000Z");

  mrp_time2_free (t);
}

static void
test_mrp_time_align_previous() {
  MrpTime *t = mrp_time2_new ();
  int hour, min, sec, year, month, day;
  mrp_time2_set_date (t, 2000, 10, 5);
  mrp_time2_set_time (t, 22, 1, 15);

  /* align hour */
  mrp_time2_align_prev (t, MRP_TIME_UNIT_HOUR);
  mrp_time2_get_time (t, &hour, &min, &sec);

  g_assert_cmpint (hour, ==, 22);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);

  /* align two hours */
  mrp_time2_align_prev (t, MRP_TIME_UNIT_TWO_HOURS);
  mrp_time2_get_time (t, &hour, &min, &sec);

  g_assert_cmpint (hour, ==, 20);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);

  /* align half day */
  mrp_time2_align_prev (t, MRP_TIME_UNIT_HALFDAY);
  mrp_time2_get_time (t, &hour, &min, &sec);

  g_assert_cmpint (hour, ==, 12);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);

  /* align day */
  mrp_time2_align_prev (t, MRP_TIME_UNIT_DAY);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 10);
  g_assert_cmpint (day, ==, 5);

  /* align week - currently hardcoded to monday */
  mrp_time2_align_prev (t, MRP_TIME_UNIT_WEEK);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 10);
  g_assert_cmpint (day, ==, 2);

  /* align month */
  mrp_time2_align_prev (t, MRP_TIME_UNIT_MONTH);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 10);
  g_assert_cmpint (day, ==, 1);

  /* align quarter */
  mrp_time2_set_date (t, 2000, 11, 5);
  mrp_time2_align_prev (t, MRP_TIME_UNIT_QUARTER);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 10);
  g_assert_cmpint (day, ==, 1);

  /* align half year */
  mrp_time2_align_prev (t, MRP_TIME_UNIT_HALFYEAR);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 7);
  g_assert_cmpint (day, ==, 1);

  /* align year */
  mrp_time2_align_prev (t, MRP_TIME_UNIT_YEAR);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 1);
  g_assert_cmpint (day, ==, 1);

  /* assert */
  if (g_test_subprocess ()) {
    mrp_time2_align_prev (t, MRP_TIME_UNIT_NONE);
    return;
  }

  g_test_trap_subprocess (NULL, 0, 0);
  g_test_trap_assert_failed ();
}

static void
test_mrp_time_align_next() {
  MrpTime *t = mrp_time2_new ();
  int hour, min, sec, year, month, day;
  mrp_time2_set_date (t, 2000, 10, 5);
  mrp_time2_set_time (t, 22, 1, 15);

  /* align hour */
  mrp_time2_align_next (t, MRP_TIME_UNIT_HOUR);
  mrp_time2_get_time (t, &hour, &min, &sec);

  g_assert_cmpint (hour, ==, 23);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);

  /* align two hours */
  mrp_time2_align_next (t, MRP_TIME_UNIT_TWO_HOURS);
  mrp_time2_get_time (t, &hour, &min, &sec);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);

  /* align half day */
  mrp_time2_align_next (t, MRP_TIME_UNIT_HALFDAY);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 12);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 10);
  g_assert_cmpint (day, ==, 6);

  /* align day */
  mrp_time2_align_next (t, MRP_TIME_UNIT_DAY);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 10);
  g_assert_cmpint (day, ==, 7);

  /* align week - currently hardcoded to monday */
  mrp_time2_align_next (t, MRP_TIME_UNIT_WEEK);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 10);
  g_assert_cmpint (day, ==, 9);

  /* align month */
  mrp_time2_align_next (t, MRP_TIME_UNIT_MONTH);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 11);
  g_assert_cmpint (day, ==, 1);

  /* align quarter */
  mrp_time2_set_date (t, 2000, 8, 5);
  mrp_time2_align_next (t, MRP_TIME_UNIT_QUARTER);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2000);
  g_assert_cmpint (month, ==, 10);
  g_assert_cmpint (day, ==, 1);

  /* align half year */
  mrp_time2_align_next (t, MRP_TIME_UNIT_HALFYEAR);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2001);
  g_assert_cmpint (month, ==, 1);
  g_assert_cmpint (day, ==, 1);

  /* align year */
  mrp_time2_align_next (t, MRP_TIME_UNIT_YEAR);
  mrp_time2_get_time (t, &hour, &min, &sec);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (hour, ==, 0);
  g_assert_cmpint (min, ==, 0);
  g_assert_cmpint (sec, ==, 0);
  g_assert_cmpint (year, ==, 2002);
  g_assert_cmpint (month, ==, 1);
  g_assert_cmpint (day, ==, 1);

  /* assert */
  if (g_test_subprocess ()) {
    mrp_time2_align_next (t, MRP_TIME_UNIT_NONE);
    return;
  }

  g_test_trap_subprocess (NULL, 0, 0);
  g_test_trap_assert_failed ();
}

static void
test_mrp_time_add_years (void)
{
  int year, month, day;
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);

  mrp_time2_add_years (t, 5);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 2020);

  mrp_time2_add_years (t, 180);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 2200);

  mrp_time2_add_years (t, 1800);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 4000);

  if (g_test_subprocess () && g_test_undefined ()) {
    mrp_time2_add_years (t, -10);
  }

  if (g_test_undefined ()) {
    g_test_trap_subprocess (NULL, 0, 0);
    g_test_trap_assert_failed ();
  }
}

static void
test_mrp_time_add_months (void)
{
  int year, month, day;
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);

  mrp_time2_add_months (t, 5);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (month, ==, 6);

  mrp_time2_add_months (t, 7);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 2016);
  g_assert_cmpint (month, ==, 1);

  mrp_time2_add_months (t, 24);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 2018);
  g_assert_cmpint (month, ==, 1);

  if (g_test_subprocess () && g_test_undefined ()) {
    mrp_time2_add_months (t, -1);
  }

  if (g_test_undefined ()) {
    g_test_trap_subprocess (NULL, 0, 0);
    g_test_trap_assert_failed ();
  }
}

static void
test_mrp_time_add_days (void)
{
  int year, month, day;
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);

  mrp_time2_add_days (t, 5);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (day, ==, 6);

  mrp_time2_add_days (t, 26);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (day, ==, 1);
  g_assert_cmpint (month, ==, 2);
  g_assert_cmpint (year, ==, 2015);

  mrp_time2_add_days (t, 365);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 2016);
  g_assert_cmpint (month, ==, 2);
  g_assert_cmpint (day, ==, 1);

  if (g_test_subprocess () && g_test_undefined ()) {
    mrp_time2_add_days (t, -1);
  }

  if (g_test_undefined ()) {
    g_test_trap_subprocess (NULL, 0, 0);
    g_test_trap_assert_failed ();
  }
}

static void
test_mrp_time_add_minutes (void)
{
  int year, month, day, hour, minutes, sec;
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);
  mrp_time2_set_time (t, 12, 0, 0);

  mrp_time2_add_minutes (t, 5);
  mrp_time2_get_date (t, &year, &month, &day);
  mrp_time2_get_time (t, &hour, &minutes, &sec);

  g_assert_cmpint (minutes, ==, 5);

  mrp_time2_add_minutes (t, 55);
  mrp_time2_get_date (t, &year, &month, &day);
  mrp_time2_get_time (t, &hour, &minutes, &sec);

  g_assert_cmpint (day, ==, 1);
  g_assert_cmpint (month, ==, 1);
  g_assert_cmpint (year, ==, 2015);
  g_assert_cmpint (minutes, ==, 0);
  g_assert_cmpint (hour, ==, 13);

  if (g_test_subprocess () && g_test_undefined ()) {
    mrp_time2_add_minutes (t, -1);
  }

  if (g_test_undefined ()) {
    g_test_trap_subprocess (NULL, 0, 0);
    g_test_trap_assert_failed ();
  }
}

static void
test_mrp_time_subtract_years (void)
{
  int year, month, day;
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);

  mrp_time2_subtract_years (t, 5);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 2010);

  mrp_time2_subtract_years (t, 210);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 1800);

  mrp_time2_subtract_years (t, 1799);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 1);

  if (g_test_subprocess () && g_test_undefined ()) {
    mrp_time2_subtract_years (t, -10);
  }

  if (g_test_undefined ()) {
    g_test_trap_subprocess (NULL, 0, 0);
    g_test_trap_assert_failed ();
  }
}

static void
test_mrp_time_subtract_months (void)
{
  int year, month, day;
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);

  mrp_time2_subtract_months (t, 5);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (month, ==, 8);
  g_assert_cmpint (year, ==, 2014);

  mrp_time2_subtract_months (t, 7);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 2014);
  g_assert_cmpint (month, ==, 1);

  mrp_time2_subtract_months (t, 24);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 2012);
  g_assert_cmpint (month, ==, 1);

  if (g_test_subprocess () && g_test_undefined ()) {
    mrp_time2_subtract_months (t, -1);
  }

  if (g_test_undefined ()) {
    g_test_trap_subprocess (NULL, 0, 0);
    g_test_trap_assert_failed ();
  }
}

static void
test_mrp_time_subtract_days (void)
{
  int year, month, day;
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);

  mrp_time2_subtract_days (t, 5);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (day, ==, 27);

  mrp_time2_subtract_days (t, 26);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (day, ==, 1);
  g_assert_cmpint (month, ==, 12);
  g_assert_cmpint (year, ==, 2014);

  mrp_time2_subtract_days (t, 365);
  mrp_time2_get_date (t, &year, &month, &day);

  g_assert_cmpint (year, ==, 2013);
  g_assert_cmpint (month, ==, 12);
  g_assert_cmpint (day, ==, 1);

  if (g_test_subprocess () && g_test_undefined ()) {
    mrp_time2_subtract_days (t, -1);
  }

  if (g_test_undefined ()) {
    g_test_trap_subprocess (NULL, 0, 0);
    g_test_trap_assert_failed ();
  }
}

static void
test_mrp_time_subtract_minutes (void)
{
  int year, month, day, hour, minutes, sec;
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);
  mrp_time2_set_time (t, 12, 0, 0);

  mrp_time2_subtract_minutes (t, 5);
  mrp_time2_get_date (t, &year, &month, &day);
  mrp_time2_get_time (t, &hour, &minutes, &sec);

  g_assert_cmpint (minutes, ==, 55);

  mrp_time2_subtract_minutes (t, 55);
  mrp_time2_get_date (t, &year, &month, &day);
  mrp_time2_get_time (t, &hour, &minutes, &sec);

  g_assert_cmpint (day, ==, 1);
  g_assert_cmpint (month, ==, 1);
  g_assert_cmpint (year, ==, 2015);
  g_assert_cmpint (minutes, ==, 0);
  g_assert_cmpint (hour, ==, 11);

  if (g_test_subprocess () && g_test_undefined ()) {
    mrp_time2_subtract_minutes (t, -1);
  }

  if (g_test_undefined ()) {
    g_test_trap_subprocess (NULL, 0, 0);
    g_test_trap_assert_failed ();
  }
}

static void
test_mrp_time_get_day_name (void)
{
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);

  const char *dayname = mrp_time2_get_day_name (t);
  g_assert_cmpstr (dayname, ==, "Thu");

  /* test borders */
  mrp_time2_set_date (t, 2015, 1, 5);

  dayname = mrp_time2_get_day_name (t);
  g_assert_cmpstr (dayname, ==, "Mon");

  mrp_time2_set_date (t, 2015, 1, 4);

  dayname = mrp_time2_get_day_name (t);
  g_assert_cmpstr (dayname, ==, "Sun");
}

static void
test_mrp_time_get_month_name (void)
{
  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2015, 1, 1);

  const char *monthname = mrp_time2_get_month_name (t);
  g_assert_cmpstr (monthname, ==, "Jan");

  mrp_time2_set_date (t, 2015, 12, 1);

  monthname = mrp_time2_get_month_name (t);
  g_assert_cmpstr (monthname, ==, "Dec");
}

static void
test_mrp_time_get_month_initial (void)
{
  MrpTime *t = mrp_time2_new ();

  mrp_time2_set_date (t, 2015, 1, 1);
  const char *month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "J");

  mrp_time2_set_date (t, 2015, 2, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "F");

  mrp_time2_set_date (t, 2015, 3, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "M");

  mrp_time2_set_date (t, 2015, 4, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "A");

  mrp_time2_set_date (t, 2015, 5, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "M");

  mrp_time2_set_date (t, 2015, 6, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "J");

  mrp_time2_set_date (t, 2015, 7, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "J");

  mrp_time2_set_date (t, 2015, 8, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "A");

  mrp_time2_set_date (t, 2015, 9, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "S");

  mrp_time2_set_date (t, 2015, 10, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "O");

  mrp_time2_set_date (t, 2015, 11, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "N");

  mrp_time2_set_date (t, 2015, 12, 1);
  month_initial = mrp_time2_get_month_initial (t);
  g_assert_cmpstr (month_initial, ==, "D");
}

static void
test_mrp_time_get_week_number (void)
{
  MrpTime *t = mrp_time2_new ();
  int year;

  mrp_time2_set_date (t, 2002, 12, 31);
  int week_number = mrp_time2_get_week_number (t, &year);

  g_assert_cmpint (year, ==, 2003);
  g_assert_cmpint (week_number, ==, 1);

  mrp_time2_set_date (t, 2003, 1, 7);
  week_number = mrp_time2_get_week_number (t, &year);

  g_assert_cmpint (year, ==, 2003);
  g_assert_cmpint (week_number, ==, 2);
}

static void
test_mrp_time_copy (void)
{
  MrpTime *t = mrp_time2_new ();
  MrpTime *copy = mrp_time2_new ();

  mrp_time2_set_date (t, 2015, 1, 1);
  mrp_time2_set_time (t, 12, 0, 0);

  mrp_time2_copy (t, copy);

  int year, month, day, hour, minute, sec;
  mrp_time2_get_date (copy, &year, &month, &day);
  mrp_time2_get_time (copy, &hour, &minute, &sec);

  g_assert_cmpint (year, ==, 2015);
  g_assert_cmpint (month, ==, 1);
  g_assert_cmpint (day, ==, 1);
  g_assert_cmpint (hour, ==, 12);
  g_assert_cmpint (minute, ==, 0);
  g_assert_cmpint (sec, ==, 0);
}

static void
test_mrp_time_compare (void)
{
  MrpTime *t1 = mrp_time2_new ();
  MrpTime *t2 = mrp_time2_new ();

  /* t2 > t1 - date*/
  mrp_time2_set_date (t1, 2010, 10, 14);
  mrp_time2_set_date (t2, 2011, 10, 14);

  int compare = mrp_time2_compare (t1, t2);
  g_assert_cmpint (compare, ==, -1);

  /* t2 == t1 - date */
  mrp_time2_set_date (t2, 2010, 10, 14);

  compare = mrp_time2_compare (t1, t2);
  g_assert_cmpint (compare, ==, 0);

  /* t2 < t1 - date*/
  mrp_time2_set_date (t2, 2009, 10, 14);

  compare = mrp_time2_compare (t1, t2);
  g_assert_cmpint (compare, ==, 1);

  /* t2 < t1 - time */
  mrp_time2_set_date (t2, 2010, 10, 14);
  mrp_time2_set_time (t1, 12, 0, 0);

  compare = mrp_time2_compare (t1, t2);
  g_assert_cmpint (compare, ==, 1);

  /* t2 > t1 - time */
  mrp_time2_set_time (t2, 12, 0, 1);

  compare = mrp_time2_compare (t1, t2);
  g_assert_cmpint (compare, ==, -1);
}

static void
test_mrp_time_decompose (void)
{
  int year, month, day, hour, minute, sec;

  MrpTime *t = mrp_time2_new ();
  mrp_time2_set_date (t, 2010, 5, 6);
  mrp_time2_set_time (t, 16, 30, 1);
  mrptime epoch = mrp_time2_get_epoch (t);

  mrp_time_decompose (epoch, &year, &month, &day, &hour, &minute, &sec);

  g_assert_cmpint (year, ==, 2010);
  g_assert_cmpint (month, ==, 5);
  g_assert_cmpint (day, ==, 6);
  g_assert_cmpint (hour, ==, 16);
  g_assert_cmpint (minute, ==, 30);
  g_assert_cmpint (sec, ==, 1);
}

static void
test_mrp_time_format (void)
{
  mrptime t = mrp_time_compose (2010, 12, 1, 12, 0, 0);

  gchar *formatstr = mrp_time_format ("%Y-%m-%d %H:%M:%S", t);
  g_assert_cmpstr (formatstr, ==, "2010-12-01 12:00:00");
  // TODO: enhance for more cases
}

gint
main (gint   argc,
      gchar *argv[])
{
  g_test_init(&argc, &argv, NULL);

  imrp_time_init();

  g_test_add_func ("/libplanner/mrp-time/from_string", test_mrp_time_from_string);
  g_test_add_func ("/libplanner/mrp-time/from_string_fails", test_mrp_time_from_string_fails);
  g_test_add_func ("/libplanner/mrp-time/to_string", test_mrp_time_to_string);
  g_test_add_func ("/libplanner/mrp-time/align_previous", test_mrp_time_align_previous);
  g_test_add_func ("/libplanner/mrp-time/align_next", test_mrp_time_align_next);
  g_test_add_func ("/libplanner/mrp-time/add_years", test_mrp_time_add_years);
  g_test_add_func ("/libplanner/mrp-time/add_months", test_mrp_time_add_months);
  g_test_add_func ("/libplanner/mrp-time/add_days", test_mrp_time_add_days);
  g_test_add_func ("/libplanner/mrp-time/add_minutes", test_mrp_time_add_minutes);
  g_test_add_func ("/libplanner/mrp-time/subtract_years", test_mrp_time_subtract_years);
  g_test_add_func ("/libplanner/mrp-time/subtract_months", test_mrp_time_subtract_months);
  g_test_add_func ("/libplanner/mrp-time/subtract_days", test_mrp_time_subtract_days);
  g_test_add_func ("/libplanner/mrp-time/subtract_minutes", test_mrp_time_subtract_minutes);
  g_test_add_func ("/libplanner/mrp-time/get_day_name", test_mrp_time_get_day_name);
  g_test_add_func ("/libplanner/mrp-time/get_month_name", test_mrp_time_get_month_name);
  g_test_add_func ("/libplanner/mrp-time/get_month_initial", test_mrp_time_get_month_initial);
  g_test_add_func ("/libplanner/mrp-time/get_week_number", test_mrp_time_get_week_number);
  g_test_add_func ("/libplanner/mrp-time/copy", test_mrp_time_copy);
  g_test_add_func ("/libplanner/mrp-time/compare", test_mrp_time_compare);

  g_test_add_func ("/libplanner/mrp-time/decompose", test_mrp_time_decompose);
  g_test_add_func ("/libplanner/mrp-time/format", test_mrp_time_format);

  g_test_add_func ("/libplanner/old-time-test", test_mrp_time_old_test);

  return g_test_run ();
}
