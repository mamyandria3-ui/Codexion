/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rivandri <rivandri@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 10:04:37 by rivandri          #+#    #+#             */
/*   Updated: 2026/12/13 17:22:30 by rivandri         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	test_heap_fifo(void)
{
	t_shared	s;
	t_heap		h;
	t_request	r;
	int			expected[5] = {4, 2, 5, 1, 3};
	int			i;

	s.scheduler = CODEXION_FIFO;
	if (heap_init(&h, 10) != 0) { printf("FAIL init\n"); return ; }
	r = (t_request){1, 3, 0}; heap_push(&s, &h, r);
	r = (t_request){2, 1, 0}; heap_push(&s, &h, r);
	r = (t_request){3, 4, 0}; heap_push(&s, &h, r);
	r = (t_request){4, 0, 0}; heap_push(&s, &h, r);
	r = (t_request){5, 2, 0}; heap_push(&s, &h, r);
	i = 0;
	while (!heap_empty(&h) && i < 5)
	{
		r = heap_pop(&s, &h);
		if (r.coder_id == expected[i])
			printf("OK FIFO pop %d id=%d\n", i, r.coder_id);
		else
			printf("FAIL FIFO pop %d id=%d (attendu %d)\n", i, r.coder_id, expected[i]);
		i++;
	}
	if (heap_peek(&h) == NULL)
		printf("OK peek NULL apres pop\n");
	heap_free(&h);
}

static void	test_heap_edf(void)
{
	t_shared	s;
	t_heap		h;
	t_request	r;
	long		dl[5] = {500, 100, 300, 200, 400};
	int			expected[5] = {100, 200, 300, 400, 500};
	int			i;

	s.scheduler = CODEXION_EDF;
	if (heap_init(&h, 10) != 0) { printf("FAIL init\n"); return ; }
	i = 0;
	while (i < 5)
	{
		r = (t_request){i + 1, i, dl[i]};
		heap_push(&s, &h, r);
		i++;
	}
	i = 0;
	while (!heap_empty(&h) && i < 5)
	{
		r = heap_pop(&s, &h);
		if (r.deadline == expected[i])
			printf("OK EDF pop %d dl=%ld\n", i, r.deadline);
		else
			printf("FAIL EDF pop %d dl=%ld (attendu %d)\n", i, r.deadline, expected[i]);
		i++;
	}
	heap_free(&h);
}

static void	test_heap_edf_tiebreak(void)
{
	t_shared	s;
	t_heap		h;
	t_request	r;

	s.scheduler = CODEXION_EDF;
	heap_init(&h, 5);
	r = (t_request){2, 1, 100}; heap_push(&s, &h, r);
	r = (t_request){1, 0, 100}; heap_push(&s, &h, r);
	r = heap_pop(&s, &h);
	if (r.arrival_seq == 0)
		printf("OK EDF tiebreak (seq 0 avant seq 1)\n");
	else
		printf("FAIL EDF tiebreak seq=%d (attendu 0)\n", r.arrival_seq);
	heap_free(&h);
}

static void	test_release(t_shared *s)
{
	long	before;
	long	after;

	before = get_time_ms();
	release_dongle(s, 0);
	after = get_time_ms();
	if (s->dongles[0].available == 1)
		printf("OK available=1\n");
	else
		printf("FAIL available=%d\n", s->dongles[0].available);
	if (s->dongles[0].cooldown_until >= before + s->dongle_cooldown
		&& s->dongles[0].cooldown_until <= after + s->dongle_cooldown)
		printf("OK cooldown set\n");
	else
		printf("FAIL cooldown=%ld (attendu entre %ld et %ld)\n",
			s->dongles[0].cooldown_until,
			before + s->dongle_cooldown,
			after + s->dongle_cooldown);
}

static void	test_stop(t_shared *s)
{
	if (is_stop(s) == 0)
		printf("OK is_stop=0 au debut\n");
	else
		printf("FAIL is_stop != 0\n");
	set_stop(s);
	if (is_stop(s) == 1)
		printf("OK is_stop=1 apres set\n");
	else
		printf("FAIL is_stop != 1 apres set\n");
	s->stop = 0;
}

static void	test_take_dongle(t_shared *s)
{
	t_coder	*c;
	int		ret;

	c = &s->coders[0];
	s->dongles[0].available = 1;
	s->dongles[0].cooldown_until = 0;
	ret = take_dongle(s, c, 0);
	if (ret == 0 && s->dongles[0].available == 0)
		printf("OK take dongle 0\n");
	else
		printf("FAIL take dongle 0 ret=%d avail=%d\n",
			ret, s->dongles[0].available);

	set_stop(s);
	ret = take_dongle(s, c, 0);
	if (ret == -1)
		printf("OK take bloque puis stop\n");
	else
		printf("FAIL take bloque ret=%d\n", ret);
	s->stop = 0;
}

static void	test_take_two(t_shared *s)
{
	t_coder	*c;
	int		ret;

	s->dongles[0].available = 1;
	s->dongles[0].cooldown_until = 0;

	c = &s->coders[0];
	ret = take_two_dongles(s, c);
	if (ret == 0 && s->dongles[0].available == 0 && s->dongles[1].available == 0)
		printf("OK take_two n=5\n");
	else
		printf("FAIL take_two ret=%d av0=%d av1=%d\n",
			ret, s->dongles[0].available, s->dongles[1].available);
	release_dongle(s, 0);
	release_dongle(s, 1);

	set_stop(s);
	ret = take_two_dongles(s, c);
	if (ret == -1)
		printf("OK take_two stop\n");
	else
		printf("FAIL take_two stop ret=%d\n", ret);
	s->stop = 0;
}

static void	test_coder_single(t_shared *s)
{
	pthread_t	t;
	long		before;

	before = get_time_ms();
	s->coders[0].compiles_done = 0;
	s->coders[0].last_compile_start = before;
	s->stop = 0;
	/* lancer UN SEUL codeur, sans monitor, pour vérifier qu'il compile */
	if (pthread_create(&t, NULL, coder_routine, &s->coders[0]) != 0)
	{
		printf("FAIL create\n");
		return ;
	}
	usleep(s->time_to_compile * 1000 + 500000);
	set_stop(s);
	pthread_join(t, NULL);
	if (s->coders[0].compiles_done >= 1)
		printf("OK coder a compile (%d fois)\n", s->coders[0].compiles_done);
	else
		printf("FAIL compiles=%d\n", s->coders[0].compiles_done);
}

int	main(int argc, char **argv)
{
	t_shared	s;

	test_heap_fifo();
	test_heap_edf();
	test_heap_edf_tiebreak();
	if (parse_args(argc, argv, &s) != 0)
		return (1);
	if (init_shared(&s) != 0)
	{
		cleanup_shared(&s);
		return (1);
	}
	t_shared	s2;
	t_request	a = {1, 0, 500};
	t_request	b = {2, 1, 100};

	s2.scheduler = CODEXION_FIFO;

	if (req_priority(&s2, &a, &b) < 0)
		fprintf(stderr, "OK fifo a avant b\n");
	if (req_priority(&s2, &b, &a) > 0)
		fprintf(stderr, "OK fifo b apres a\n");

	s2.scheduler = CODEXION_EDF;

	if (req_priority(&s2, &a, &b) > 0)
		fprintf(stderr, "OK edf b avant a\n");
	if (req_priority(&s, &a, &b) < 0)
		fprintf(stderr, "OK edf b prioritaire\n");

	test_stop(&s);
	test_release(&s);
	test_take_dongle(&s);
	test_take_two(&s);
	test_coder_single(&s);
	printf("init OK: n = %d\n", s.n);
	printf("coders[0].id=%d\n", s.coders[0].id);
	printf("dongles[0].available=%d\n", s.dongles[0].available);
	cleanup_shared(&s);
	return (0);
}
